#include <cmath>
#include <iostream>
#include <string>

struct Vec3 {
    double x;
    double y;
    double z;
};

struct Quat {
    double x;
    double y;
    double z;
    double w;
};

static Vec3 cross(const Vec3& p, const Vec3& q) {
    return {
        p.y * q.z - p.z * q.y,
        p.z * q.x - p.x * q.z,
        p.x * q.y - p.y * q.x
    };
}

static Vec3 rotate_vec(const Vec3& v, const Quat& q) {
    Vec3 u{q.x, q.y, q.z};
    Vec3 c1 = cross(u, v);
    Vec3 c2 = cross(u, c1);
    return {
        v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
        v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
        v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
    };
}

static long long round_milli(double val) {
    return static_cast<long long>(std::llround(val * 1000.0));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mode;
    if (!(std::cin >> mode)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    const double pi = std::acos(-1.0);
    const Vec3 avant_repos{0.0, 0.0, -1.0};
    const Vec3 haut_repos{0.0, 1.0, 0.0};

    int erreurs = 0;

    for (int i = 1; i <= N; ++i) {
        double a_deg, b_deg;
        std::cin >> a_deg >> b_deg;

        double ha = (a_deg * pi / 180.0) * 0.5;
        double hb = (b_deg * pi / 180.0) * 0.5;

        double cos_ha = std::cos(ha);
        double sin_ha = std::sin(ha);
        double cos_hb = std::cos(hb);
        double sin_hb = std::sin(hb);

        Quat q_envoye{
            cos_ha * sin_hb,
            sin_ha * cos_hb,
            -sin_ha * sin_hb,
            cos_ha * cos_hb
        };

        double raw[4] = {q_envoye.x, q_envoye.y, q_envoye.z, q_envoye.w};

        Quat q_relu{};
        if (mode == "WXYZ") {
            q_relu = {raw[1], raw[2], raw[3], raw[0]};
        } else {
            q_relu = {raw[0], raw[1], raw[2], raw[3]};
        }

        Vec3 a_env = rotate_vec(avant_repos, q_envoye);
        Vec3 h_env = rotate_vec(haut_repos, q_envoye);

        Vec3 a_rec = rotate_vec(avant_repos, q_relu);
        Vec3 h_rec = rotate_vec(haut_repos, q_relu);

        long long eax = round_milli(a_env.x);
        long long eay = round_milli(a_env.y);
        long long eaz = round_milli(a_env.z);
        long long ehx = round_milli(h_env.x);
        long long ehy = round_milli(h_env.y);
        long long ehz = round_milli(h_env.z);

        long long rax = round_milli(a_rec.x);
        long long ray = round_milli(a_rec.y);
        long long raz = round_milli(a_rec.z);
        long long rhx = round_milli(h_rec.x);
        long long rhy = round_milli(h_rec.y);
        long long rhz = round_milli(h_rec.z);

        bool avant_ok = (eax == rax && eay == ray && eaz == raz);
        bool haut_ok = (ehx == rhx && ehy == rhy && ehz == rhz);

        std::string verdict;
        if (avant_ok && haut_ok) {
            verdict = "JUSTE";
        } else {
            ++erreurs;
            verdict = avant_ok ? "RENVERSE" : "FAUX";
        }

        std::cout << i << " ENVOYE "
                  << eax << ' ' << eay << ' ' << eaz << ' '
                  << ehx << ' ' << ehy << ' ' << ehz << '\n';
        std::cout << i << " RECU "
                  << rax << ' ' << ray << ' ' << raz << ' '
                  << rhx << ' ' << rhy << ' ' << rhz << ' ' << verdict << '\n';
    }

    std::cout << "ERREURS " << erreurs << " SUR " << N << '\n';

    return 0;
}
