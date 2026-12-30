CXX ?= c++
SRC = ../src
INC = -I$(SAMTOOLS) -I$(HTSLIB) -I$(SRC)/junctions -I$(SRC)/utils $(addprefix -iquote$(SRC)/utils/bedtools/,bedFile fileType gzstream lineFileUtilities)
mg-junctions: junctions.cpp $(SRC)/junctions/junctions_extractor.cc
	$(CXX) -std=c++14 -O3 $(INC) $(CPPFLAGS) $^ $(LDFLAGS) -lhts $(LDLIBS) -o $@
