#include <format>
#include <iostream>

#include "AVX2Search.h"
#include "BFSearch.h"
#include "BloomFilter.h"
#include "BloomFilterTree.h"
#include "DBUtility.h"


int main() {
    BloomFilterTree tree(2,82,6);
    dbu::record *t = dbu::gen(100);
    tree.build(t,100,10);

    Node * tmp = tree.root;

    while (false && tmp != nullptr) {
        std::cout << tmp->startKey <<"-"<<tmp->endKey<<"-"<<tmp->filter->isLeaf<<"-"<<tmp->filter->array_len<<"-" << std::endl;
        tmp = tmp->children[0];
    }

    const std::string key = t[67].value;
    const std::string key1 = t[68].value;
    //const std::string key1 = "31245";

    const std::string keys[2]{key,key1};

    /*
    res = avx2::levelSearch(&tree.leafs, key);
    std::cout<<"levelSize: "<<res->size()<<std::endl;
    for (auto a : *res) {
        for (int i = a->startKey; i <= a->endKey; i++) {
            if (!key.compare(t[i].value)) {
                std::cout <<i << " - " << t[i].value << std::endl;
            }
        }
    }
    std::cout<<"FA "<<tree.leafs[1]->filter->array[1]<<std::endl;
    */
    std::vector<Node *> * trees = new std::vector<Node *>[2];
    trees[0].push_back(tree.root);
    trees[1].push_back(tree.root);
    const std::vector<Node *> *res = avx2::conjunctionSearch(trees, keys);
    std::cout<<"T1"<<std::endl;
    if (res != nullptr) {
        std::cout<<res->size()<<std::endl;
        for (auto a : *res) {
            for (size_t i = a->startKey; i <= a->endKey; i++) {
                if (!keys[0].compare(t[i].value) || !keys[1].compare(t[i].value)) {
                    std::cout <<i << " - " << t[i].value << std::endl;
                }
            }
        }
    }
    const std::vector<Node *> *res1 = bfstd::conjunctionSearch(trees, keys);
    std::cout<<"T2"<<std::endl;
    if (res1 != nullptr) {
        std::cout<<res1->size()<<std::endl;
        for (auto a : *res1) {
            for (size_t i = a->startKey; i <= a->endKey; i++) {
                if (!keys[0].compare(t[i].value) || !keys[1].compare(t[i].value)) {
                    std::cout <<i << " - " << t[i].value << std::endl;
                }
            }
        }
    }
    tree.deleteTree(tree.root->children);
    delete tree.root;
    delete[] trees;
    //delete res;
    delete[] t;
    return 0;
}
