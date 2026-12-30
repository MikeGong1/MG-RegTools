# MGRegTools

Single-pass splice junction extraction based on RegTools 0.5.1. Filters coordinate-sorted BAM records before generating BED12 junctions.

This executable implements a specific filtering policy. Inspect the mapping quality, tag and intron settings before using it on other alignments.

This repository builds on [griffithlab/regtools](https://github.com/griffithlab/regtools). See the [baseline documentation](https://github.com/MikeGong1/MGRegTools/blob/ac0dde353b4b42754f4aa01e4a13af173f792815/README.md) and the [MG source revision](https://github.com/MikeGong1/MGRegTools/tree/5b8608646493f17647fbd835fd03f19279e2ab32) for the two code snapshots.

## What changed

- [mg/junctions.cpp](mg/junctions.cpp) — Reads BAM records once. It keeps MAPQ 255 and rejects integer vW values 2 through 7. Accepted alignments go directly to the 0.5.1 junction extractor.
- [mg/junctions.cpp](mg/junctions.cpp) — Checks sorting and coordinate limits with an in-memory index. No intermediate filtered BAM or BAI is written. The extractor parses -a 8 -m 50 -M 500000 -s 0 using the original option parser.

## Performance and memory

Run the build with zlib and an installed HTSlib. This specialized workflow needs the modified sam_utils.h from MGSAMtools and HTSlib 1.25. The timing covers quickcheck through final gzip output for 48 regional BAMs on one Xeon Gold 6330 core. Times sum individual files. RSS is the maximum process high-water mark, not aggregate pipeline memory. Both workflows use RegTools 0.5.1. The baseline filters through SAM text, then materializes BAM and BAI before extraction.

These measurements come from development builds. Unless specified otherwise, elapsed time and peak RSS are medians across runs. A fresh build can differ with the compiler, linked libraries and input. Times are wall-clock seconds. Speedup is baseline time divided by MG time. Peak RSS is in MiB. Negative RSS changes indicate savings.

| Workload | Baseline (s) | MG (s) | Speedup | Baseline RSS | MG RSS | RSS change |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Pipeline to final BED12.gz | 197.462 | 17.3 | 11.41× | 12.72 | 5.87 | -53.9% |
| Also retain BAM and BAI | 197.462 | 87.563 | 2.26× | 12.72 | 11.18 | -12.1% |

## Result agreement and limits

All 38,790 BED12 rows matched in order, names, coordinates, strand and counts. Compressed bytes matched except for the gzip timestamp. The second row uses a separate materializing pipeline with optimized SAMtools. Use that approach when the filtered alignments are also required. These ratios describe the entire workflow, not the standalone RegTools command.

## Quick start

Run these commands in an environment with the [upstream prerequisites](https://github.com/MikeGong1/MGRegTools/blob/ac0dde353b4b42754f4aa01e4a13af173f792815/README.md). Replace example paths with your own.

```bash
git clone --branch mg-optimized https://github.com/MikeGong1/MGRegTools.git
cd MGRegTools
make -C mg SAMTOOLS=/path/to/MGSAMtools HTSLIB=/path/to/htslib/include LDFLAGS=-L/path/to/htslib/lib LDLIBS=-lz
mg/mg-junctions input.bam > junctions.bed
```

[Build and usage notes](MG.md) · [Source changes](https://github.com/MikeGong1/MGRegTools/compare/ac0dde353b4b42754f4aa01e4a13af173f792815...5b8608646493f17647fbd835fd03f19279e2ab32)

## License

See the [upstream license](LICENSE). MITNC applies only to separately licensable original MG contributions, including the new documentation and benchmark commentary. Upstream materials, third-party components, and rights already granted remain governed by their existing terms. See [MIT + NO CLAUDE (MITNC-1.0)](LICENSE-MG.txt) for the exclusion and its scope.

## Citation

Please cite the original method and identify the software revision used in your analysis. For this MG source snapshot, cite [MikeGong1, MGRegTools (2026), 5b8608646493](https://github.com/MikeGong1/MGRegTools/tree/5b8608646493f17647fbd835fd03f19279e2ab32). [CITATION.cff](CITATION.cff) contains the software citation.

- [Integrated analysis of genomic and transcriptomic data for the discovery of splice-associated variants in cancer. Nature Communications, 2023](https://doi.org/10.1038/s41467-023-37266-6)
