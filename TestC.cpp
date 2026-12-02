

#include <format>
#include <iostream>
#include <chrono>

#include "AVX2Search.h"
#include "BFSearch.h"
#include "BloomFilter.h"
#include "BloomFilterTree.h"
#include "DBUtility.h"

// #ofitemsinDB d m k p
int main(int argc, char *argv[]) {
    if (argc != 6) {
        std::cout<<"Wrong number of arguments!"<<std::endl;
        return -1;
    }
    int n = std::stoi(argv[1]);
    int d = std::stoi(argv[2]);
    int m = std::stoi(argv[3]);
    int k = std::stoi(argv[4]);
    int p = std::stoi(argv[5]);
    BloomFilterTree tree(d,m,k);
    BloomFilterTree tree2(d,m,k);
    dbu::record *t = dbu::gen(n);
    dbu::record *t2 = dbu::gen(n);
    tree.build(t,n,p);
    tree2.build(t2,n,p);

    const std::string key = t[n/7].value;
    std::cout <<"Key: " << key << std::endl;
    const std::string key1 = t2[n/7].value;
    std::cout <<"Key1: " << key1 << std::endl;
    //const std::string key1 = "31245";
    const std::string keys[2]{key,key1};

    std::vector<Node *> * trees = new std::vector<Node *>[2];
    trees[0].push_back(tree.root);
    trees[1].push_back(tree2.root);

    std::chrono::time_point avxstart = std::chrono::high_resolution_clock::now();
    const std::vector<Node *> *res = avx2::conjunctionSearch(trees, keys);
    std::chrono::time_point avxend = std::chrono::high_resolution_clock::now();
    if (res != nullptr) {
        for (auto a : *res) {
            for (size_t i = a->startKey; i <= a->endKey; i++) {
                if (!keys[0].compare(t[i].value) || !keys[1].compare(t2[i].value)) {
                    std::cout<<"Found AVX: " <<i << " - " << t[i].value << std::endl;
                    std::cout<<"Found AVX: " <<i << " - " << t2[i].value << std::endl;
                }
            }
        }
    }
    else {
        std::cout<<"AVX Not Found!"<<std::endl;
    }
    std::chrono::time_point bfstart = std::chrono::high_resolution_clock::now();
    const std::vector<Node *> *res1 = bfstd::conjunctionSearch(trees, keys);
    std::chrono::time_point bfend = std::chrono::high_resolution_clock::now();
    if (res1 != nullptr) {
        for (auto a : *res1) {
            for (size_t i = a->startKey; i <= a->endKey; i++) {
                if (!keys[0].compare(t[i].value) || !keys[1].compare(t2[i].value)) {
                    std::cout<<"Found BF: " <<i << " - " << t[i].value << std::endl;
                    std::cout<<"Found BF: " <<i << " - " << t2[i].value << std::endl;
                }
            }
        }
    }
    else {
        std::cout<<"BF Not Found!"<<std::endl;
    }

    std::chrono::duration<double, std::milli> avxms = avxend - avxstart;
    std::chrono::duration<double, std::milli> bfms = bfend - bfstart;
    std::cout <<"AVX T: " << avxms.count() << "ms\n";
    std::cout <<"BF T: " << bfms.count() << "ms\n";
    tree.deleteTree(tree.root->children);
    delete tree.root;
    delete[] trees;
    //delete res;
    delete[] t;
    return 0;
}
