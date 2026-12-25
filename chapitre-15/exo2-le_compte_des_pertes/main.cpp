#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    uint64_t I, B;
    if (!(std::cin >> I >> B)) {
        return 0;
    }

    size_t N;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "RECUS 0\n";
        std::cout << "DOUBLONS 0\n";
        std::cout << "ATTENDUS 0\n";
        std::cout << "PERDUS 0\n";
        std::cout << "TAUX 0.00\n";
        std::cout << "RAFALE 0\n";
        std::cout << "SILENCE 0\n";
        std::cout << "VERDICT FLUIDE\n";
        return 0;
    }

    std::vector<uint64_t> paquets(N);
    for (size_t i = 0; i < N; ++i) {
        std::cin >> paquets[i];
    }

    std::sort(paquets.begin(), paquets.end());
    paquets.erase(std::unique(paquets.begin(), paquets.end()), paquets.end());

    uint64_t r = static_cast<uint64_t>(paquets.size());
    uint64_t d = static_cast<uint64_t>(N) - r;

    uint64_t min_id = paquets.front();
    uint64_t max_id = paquets.back();
    uint64_t a = max_id - min_id + 1;
    uint64_t p = a - r;

    // Taux en centièmes de pourcent, arrondi entier au plus proche (moitié vers le haut)
    uint64_t taux_centiemes = (p * 10000ULL + a / 2ULL) / a;
    uint64_t partie_entiere = taux_centiemes / 100ULL;
    uint64_t partie_decimale = taux_centiemes % 100ULL;

    uint64_t rafale = 0;
    for (size_t i = 1; i < paquets.size(); ++i) {
        uint64_t ecart = paquets[i] - paquets[i - 1];
        if (ecart > 1ULL) {
            uint64_t trou = ecart - 1ULL;
            if (trou > rafale) {
                rafale = trou;
            }
        }
    }

    uint64_t silence = (rafale + 1ULL) * I;

    std::cout << "RECUS " << r << '\n';
    std::cout << "DOUBLONS " << d << '\n';
    std::cout << "ATTENDUS " << a << '\n';
    std::cout << "PERDUS " << p << '\n';
    std::cout << "TAUX " << partie_entiere << '.';
    if (partie_decimale < 10ULL) {
        std::cout << '0';
    }
    std::cout << partie_decimale << '\n';
    std::cout << "RAFALE " << rafale << '\n';
    std::cout << "SILENCE " << silence << '\n';
    std::cout << (silence > B ? "VERDICT FIGE\n" : "VERDICT FLUIDE\n");

    return 0;
}
