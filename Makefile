CXX=g++
CFLAGS=-std=c++23 -mavx2
src=AVX2Search.cpp BloomFilter.cpp BloomFilterTree.cpp DBUtility.cpp BFSearch.cpp MurmurHash3.cpp
test:
	$(CXX) $(CFLAGS) Test.cpp $(src) -o test