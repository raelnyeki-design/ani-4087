#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long N;
    if (!(std::cin >> N)) {
        return 0;
    }

    long long bonds_sans = 0;
    long long bonds_avec = 0;
    long long recul_max_sans = 0;
    long long recul_max_avec = 0;
    long long desordre = 0;
    long long jetes = 0;

    bool has_sans = false;
    long long last_n_sans = 0;
    long long last_x_sans = 0;

    bool has_avec = false;
    long long last_n_avec = 0;
    long long last_x_avec = 0;

    bool has_max_n = false;
    long long max_n_recu = 0;

    for (long long i = 1; i <= N; ++i) {
        long long n, x;
        std::cin >> n >> x;

        if (has_max_n && n < max_n_recu) {
            ++desordre;
        }
        if (!has_max_n || n > max_n_recu) {
            max_n_recu = n;
            has_max_n = true;
        }

        // Récepteur SANS : applique toujours
        if (has_sans) {
            if (n < last_n_sans) {
                ++bonds_sans;
            }
            long long recul = last_x_sans - x;
            if (recul > recul_max_sans) {
                recul_max_sans = recul;
            }
        }
        last_n_sans = n;
        last_x_sans = x;
        has_sans = true;

        // Récepteur AVEC : jette si n < last_n_avec
        bool jete = false;
        if (!has_avec) {
            last_n_avec = n;
            last_x_avec = x;
            has_avec = true;
        } else if (n < last_n_avec) {
            jete = true;
            ++jetes;
        } else {
            if (n < last_n_avec) {
                ++bonds_avec;
            }
            long long recul = last_x_avec - x;
            if (recul > recul_max_avec) {
                recul_max_avec = recul;
            }
            last_n_avec = n;
            last_x_avec = x;
        }

        if (jete) {
            std::cout << i << ' ' << n << " SANS " << x << " AVEC JETE\n";
        } else {
            std::cout << i << ' ' << n << " SANS " << x << " AVEC " << last_x_avec << '\n';
        }
    }

    std::cout << "BONDS SANS " << bonds_sans << " AVEC " << bonds_avec << '\n';
    std::cout << "RECUL_MAX SANS " << recul_max_sans << " AVEC " << recul_max_avec << '\n';
    std::cout << "DESORDRE " << desordre << " SUR " << N << '\n';
    std::cout << "JETES " << jetes << '\n';

    return 0;
}
