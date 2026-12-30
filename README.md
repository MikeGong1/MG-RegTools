# MGRegTools

Single-core pipeline comparison with SAMtools 1.25 and RegTools 0.5.1 on 48 BAM files.

| Workload | Speedup | Peak RSS vs. baseline |
| --- | ---: | ---: |
| Filter and extract directly to BED12.gz | 11.41× | 53.9% lower |

All 38,790 BED12 rows matched. Only the gzip timestamp differed. The direct path skips intermediate BAM and BAI files.
