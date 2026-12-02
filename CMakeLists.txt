cmake_minimum_required(VERSION 3.15)
project(PracaDyplomowa LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app main.cpp
        AVX2Search.h
        AVX2Search.cpp
        BloomFilter.h
        BloomFilter.cpp
        BloomFilterTree.h
        BloomFilterTree.cpp
        DBUtility.h
        DBUtility.cpp
        MurmurHash3.h
        MurmurHash3.cpp
        node.h
        BFSearch.h
        BFSearch.cpp
)

target_compile_options(app PRIVATE -mavx2)

add_executable(testC TestC.cpp
        AVX2Search.h
        AVX2Search.cpp
        BloomFilter.h
        BloomFilter.cpp
        BloomFilterTree.h
        BloomFilterTree.cpp
        DBUtility.h
        DBUtility.cpp
        MurmurHash3.h
        MurmurHash3.cpp
        node.h
        BFSearch.h
        BFSearch.cpp
)
target_compile_options(testC PRIVATE -mavx2)
add_executable(Test Test.cpp
        AVX2Search.h
        AVX2Search.cpp
        BloomFilter.h
        BloomFilter.cpp
        BloomFilterTree.h
        BloomFilterTree.cpp
        DBUtility.h
        DBUtility.cpp
        MurmurHash3.h
        MurmurHash3.cpp
        node.h
        BFSearch.h
        BFSearch.cpp
)
target_compile_options(Test PRIVATE -mavx2)