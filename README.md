# MG-RegTools

Single-core pipeline comparison with SAMtools 1.25 and RegTools 0.5.1 on 48 BAM files.

| Workload | Speedup | Peak RSS vs. baseline |
| --- | ---: | ---: |
| Filter and extract directly to BED12.gz | 11.41× | 53.9% lower |

All 38,790 BED12 rows matched. Only the gzip timestamp differed. The direct path skips intermediate BAM and BAI files.

## Quick start

Download the Linux x86-64 archive and its SHA-256 file from [v1.0.0](https://github.com/MikeGong1/MG-RegTools/releases/tag/v1.0.0). Run these commands in the download directory, replacing the example inputs with your own.

```bash
sha256sum -c MG-RegTools-v1.0.0-linux-x86_64.tar.gz.sha256
tar -xzf MG-RegTools-v1.0.0-linux-x86_64.tar.gz
export PATH="$PWD/MG-RegTools-v1.0.0-linux-x86_64/bin:$PATH"
mg-junctions input.bam > junctions.bed
```

Use a coordinate-sorted BAM. This specialized extractor keeps MAPQ 255, excludes integer vW tags from 2 through 7 and uses junction settings `-a 8 -m 50 -M 500000 -s 0`. It does not provide the other RegTools commands. [Upstream documentation](https://github.com/griffithlab/regtools).

## Citation and license

Cite [MikeGong1, MG-RegTools v1.0.0](https://github.com/MikeGong1/MG-RegTools/releases/tag/v1.0.0) and the original research listed in [CITATION.cff](CITATION.cff).

[MIT + NO CLAUDE (MITNC-1.0)](LICENSE-MG.txt) covers separately licensable original MG contributions. Upstream and third-party licenses remain in effect.
