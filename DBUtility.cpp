

#include "DBUtility.h"

#include <format>
#include <random>
#include <string>

static constexpr char alphanum[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";


dbu::record* dbu::gen(size_t n) {
    std::srand(std::time({}));
    dbu::record* r = new dbu::record[n];
    for (size_t i=0; i<n; i++) {
        std::string tmp_s;
        tmp_s.reserve(10);

        for (int i = 0; i < 10; ++i) {
            tmp_s += alphanum[std::rand() % (sizeof(alphanum) - 1)];
        }
        r[i].key = i;
        r[i].value = tmp_s;
    }
    return r;
}
