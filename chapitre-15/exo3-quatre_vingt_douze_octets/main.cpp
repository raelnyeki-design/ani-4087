#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct TypeInfo {
    uint64_t taille;
    uint64_t alignement;
};

static TypeInfo info_type(const std::string& nom) {
    if (nom == "U8" || nom == "BOOL") {
        return {1, 1};
    }
    if (nom == "U16") {
        return {2, 2};
    }
    if (nom == "U32" || nom == "F32") {
        return {4, 4};
    }
    if (nom == "F64") {
        return {8, 8};
    }
    if (nom == "VEC3") {
        return {12, 4};
    }
    if (nom == "QUAT") {
        return {16, 4};
    }
    if (nom == "POSE") {
        return {28, 4};
    }
    return {0, 1};
}

static uint64_t aligner_up(uint64_t val, uint64_t align) {
    if (align <= 1) {
        return val;
    }
    uint64_t rem = val % align;
    return (rem == 0) ? val : (val + (align - rem));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    size_t K;
    if (!(std::cin >> K)) {
        return 0;
    }

    std::vector<std::string> types(K);
    for (size_t i = 0; i < K; ++i) {
        std::cin >> types[i];
    }

    uint64_t offset = 0;
    uint64_t brut = 0;
    uint64_t max_align = 1;

    for (size_t i = 0; i < K; ++i) {
        TypeInfo info = info_type(types[i]);
        offset = aligner_up(offset, info.alignement);
        std::cout << (i + 1) << ' ' << types[i] << ' ' << offset << '\n';
        offset += info.taille;
        brut += info.taille;
        if (info.alignement > max_align) {
            max_align = info.alignement;
        }
    }

    uint64_t structure = (K == 0) ? 0 : aligner_up(offset, max_align);
    uint64_t datagramme = structure + 28;

    std::cout << "BRUT " << brut << '\n';
    std::cout << "STRUCTURE " << structure << '\n';
    std::cout << "DATAGRAMME " << datagramme << '\n';

    size_t L;
    if (!(std::cin >> L)) {
        return 0;
    }

    for (size_t i = 0; i < L; ++i) {
        uint64_t P, H;
        std::cin >> P >> H;
        uint64_t o = structure * P * H;
        uint64_t dixiemes = (o * 10 + 512) / 1024;
        uint64_t ko_entier = dixiemes / 10;
        uint64_t ko_dec = dixiemes % 10;
        std::cout << P << ' ' << H << ' ' << o << ' ' << ko_entier << '.' << ko_dec << '\n';
    }

    return 0;
}
