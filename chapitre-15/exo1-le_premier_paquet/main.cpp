#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

static uint32_t read_u32_be(const std::vector<uint32_t>& bytes, size_t offset) {
    return (bytes[offset] << 24) |
           (bytes[offset + 1] << 16) |
           (bytes[offset + 2] << 8) |
           bytes[offset + 3];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    uint32_t M;
    if (!(std::cin >> M)) {
        return 0;
    }

    size_t N;
    if (!(std::cin >> N)) {
        return 0;
    }

    uint64_t k_recus = 0;
    uint64_t s_soi = 0;
    uint64_t v_invalides = 0;

    for (size_t i = 1; i <= N; ++i) {
        size_t n;
        std::cin >> n;

        std::vector<uint32_t> bytes(n);
        for (size_t j = 0; j < n; ++j) {
            std::string hex_byte;
            std::cin >> hex_byte;
            bytes[j] = static_cast<uint32_t>(std::stoul(hex_byte, nullptr, 16));
        }

        if (n != 8) {
            std::cout << i << " INVALIDE\n";
            ++v_invalides;
            continue;
        }

        uint32_t sender_id = read_u32_be(bytes, 0);
        uint32_t counter = read_u32_be(bytes, 4);

        if (sender_id == M) {
            std::cout << i << " SOI\n";
            ++s_soi;
        } else {
            std::cout << i << ' ' << sender_id << ' ' << counter << '\n';
            ++k_recus;
        }
    }

    std::cout << "RECUS " << k_recus
              << " SOI " << s_soi
              << " INVALIDES " << v_invalides << '\n';

    return 0;
}
