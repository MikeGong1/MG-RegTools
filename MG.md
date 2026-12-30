# MG-RegTools

Add single-pass filtered BAM junction extraction

Build with `make -C mg SAMTOOLS=/path/to/MG-SAMtools HTSLIB=/path/to/htslib/include` using the mg-optimized SAMtools headers and HTSlib 1.25. Set LDFLAGS to locate libhts if needed. Run `mg/mg-junctions input.bam > junctions.bed`. This specialized workflow uses MAPQ 255, a vW tag filter and fixed junction parameters in mg/junctions.cpp.

Base revision `ac0dde353b4b42754f4aa01e4a13af173f792815`
