#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long M;
    std::string mode;
    if (!(std::cin >> M >> mode)) {
        return 0;
    }

    long long ex, ey, ez;
    std::cin >> ex >> ey >> ez;

    int C;
    std::cin >> C;
    std::vector<std::string> couleurs(C);
    for (int i = 0; i < C; ++i) {
        std::cin >> couleurs[i];
    }

    int N;
    std::cin >> N;

    const long long avant_x[4] = {0, -1, 0, 1};
    const long long avant_z[4] = {-1, 0, 1, 0};
    const long long droite_x[4] = {1, 0, -1, 0};
    const long long droite_z[4] = {0, -1, 0, 1};

    std::unordered_map<long long, std::string> couleur_par_id;
    long long poses_dessinees = 0;
    bool ecran_uni = false;

    for (int i = 0; i < N; ++i) {
        long long id, hx, hy, hz, k;
        std::cin >> id >> hx >> hy >> hz >> k;

        if (mode == "FILTRE" && id == M) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        auto it = couleur_par_id.find(id);
        if (it == couleur_par_id.end()) {
            size_t rang = couleur_par_id.size();
            std::string c = couleurs[rang % static_cast<size_t>(C)];
            it = couleur_par_id.emplace(id, c).first;
        }

        int k_norm = static_cast<int>(((k % 4) + 4) % 4);
        long long fx = avant_x[k_norm];
        long long fz = avant_z[k_norm];
        long long rx = droite_x[k_norm];
        long long rz = droite_z[k_norm];

        long long gx = hx + 100 * fx;
        long long gy = hy;
        long long gz = hz + 100 * fz;

        std::cout << id << " COULEUR " << it->second
                  << " REGARD " << gx << ' ' << gy << ' ' << gz << '\n';

        long long vx = ex - hx;
        long long vy = ey - hy;
        long long vz = ez - hz;

        long long G = vx * rx + vz * rz;
        long long F = vx * fx + vz * fz;

        if (std::llabs(G) < 90 && std::llabs(vy) < 110 && std::llabs(F) < 100) {
            ecran_uni = true;
        }

        ++poses_dessinees;
    }

    long long q = 3 * poses_dessinees;
    std::cout << "DESSINES " << poses_dessinees << " CUBES " << q << '\n';
    std::cout << (ecran_uni ? "ECRAN UNI" : "ECRAN NORMAL") << '\n';

    return 0;
}
