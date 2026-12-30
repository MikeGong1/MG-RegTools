// Extract filtered junctions in one pass.
#include <iostream>
#include <memory>
#include <stdexcept>
#include "htslib/bgzf.h"
#include "htslib/sam.h"
#include "sam_utils.h"
#include "junctions_extractor.h"

static void extract(const char *path) {
    using namespace std;
    unique_ptr<htsFile, decltype(&hts_close)> in(sam_open(path, "rb"), hts_close);
    if (!in || in->format.format != bam)
        throw runtime_error("输入必须是原流程使用的 BAM");
    unique_ptr<sam_hdr_t, decltype(&sam_hdr_destroy)> hdr(sam_hdr_read(in.get()), sam_hdr_destroy);
    unique_ptr<bam1_t, decltype(&bam_destroy1)> rec(bam_init1(), bam_destroy1);
    if (!hdr || !rec) throw runtime_error("无法读取 BAM 表头或分配读段");

    // 旧流程在过滤后建 BAI。沿用 HTSlib 对排序和坐标范围的检查，
    // 使用输入的虚拟偏移，索引只作校验，不向磁盘写出。
    BGZF *stream = in->fp.bgzf;
    unique_ptr<hts_idx_t, decltype(&hts_idx_destroy)> idx(
        hts_idx_init(hdr->n_targets, HTS_FMT_BAI, bgzf_tell(stream), 14, 5),
        hts_idx_destroy);
    if (!idx) throw runtime_error("无法初始化 BAI 校验");

    // 0.5.1 的带参构造函数误把锚定长度赋给最小内含子长度。
    // 与生产命令一样调用 parse_options，记录从下方的循环直接传入。
    JunctionsExtractor consumer;
    char cmd[] = "extract", a[] = "-a", anchor[] = "8", m[] = "-m", low[] = "50";
    char M[] = "-M", high[] = "500000", s[] = "-s", strand[] = "0", input[] = "<stream>";
    char *args[] = {cmd, a, anchor, m, low, M, high, s, strand, input, nullptr};
    if (consumer.parse_options(sizeof args / sizeof *args - 1, args) != 0)
        throw runtime_error("RegTools 参数解析失败");
    int rc;
    while ((rc = sam_read1(in.get(), hdr.get(), rec.get())) >= 0) {
        const bam1_core_t &c = rec->core;
        if (c.qual < 255) continue;
        int reject = sam_reject_int_tag(rec.get(), "vW", 2, 7);
        if (reject < 0) throw runtime_error("读取辅助标签失败");
        if (reject) continue;
        if (hts_idx_push(idx.get(), c.tid, c.pos, bam_endpos(rec.get()),
                         bgzf_tell(stream), !(c.flag & BAM_FUNMAP)) < 0)
            throw runtime_error("过滤后的 BAM 记录无法建立 BAI");
        if (c.n_cigar > 1 && c.tid < 0)
            throw runtime_error("带多个 CIGAR 操作的读段缺少参考序列");
        if (consumer.parse_alignment_into_junctions(hdr.get(), rec.get()) != 0)
            throw runtime_error("RegTools 处理读段失败");
    }
    if (rc < -1 || hts_idx_finish(idx.get(), bgzf_tell(stream)) < 0)
        throw runtime_error("BAM 读取或校验失败");
    if (hts_close(in.release()) < 0) throw runtime_error("关闭 BAM 失败");
    consumer.print_all_junctions();
    if (!cout.flush()) throw runtime_error("写入接头表失败");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "用法  mg-junctions 输入.bam > 接头.bed\n";
        return 1;
    }
    try {
        extract(argv[1]);
    } catch (const std::exception &e) {
        std::cerr << "mg-junctions  " << e.what() << '\n';
        return 1;
    }
    return 0;
}
