#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose {
    long long t;
    long long x;
    long long l;
};

static double wrap_angle_360(double angle) {
    double res = std::fmod(angle, 360.0);
    if (res < 0.0) {
        res += 360.0;
    }
    if (res >= 360.0) {
        res -= 360.0;
    }
    return res;
}

static double round_tenth(double val) {
    double res = std::round(val * 10.0) / 10.0;
    if (res == 0.0) {
        res = 0.0;
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    std::vector<Pose> poses(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> poses[i].t >> poses[i].x >> poses[i].l;
    }

    int M;
    std::cin >> M;

    std::vector<long long> instants(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> instants[i];
    }

    double max_saut_brut = 0.0;
    double max_saut_lisse = 0.0;

    bool has_prev = false;
    double prev_x_brut = 0.0;
    double prev_x_lisse = 0.0;

    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < M; ++i) {
        long long u = instants[i];

        // BRUT : dernière pose avec t <= u, sinon première
        size_t idx_brut = 0;
        if (u < poses[0].t) {
            idx_brut = 0;
        } else {
            size_t lo = 0, hi = poses.size() - 1;
            while (lo < hi) {
                size_t mid = lo + (hi - lo + 1) / 2;
                if (poses[mid].t <= u) {
                    lo = mid;
                } else {
                    hi = mid - 1;
                }
            }
            idx_brut = lo;
        }

        long long xb = poses[idx_brut].x;
        long long lb = poses[idx_brut].l;

        // LISSE : interpolation linéaire sur x et chemin le plus court sur l
        double x_lisse_raw = 0.0;
        double l_lisse_raw = 0.0;

        if (u <= poses.front().t) {
            x_lisse_raw = static_cast<double>(poses.front().x);
            l_lisse_raw = wrap_angle_360(static_cast<double>(poses.front().l));
        } else if (u >= poses.back().t) {
            x_lisse_raw = static_cast<double>(poses.back().x);
            l_lisse_raw = wrap_angle_360(static_cast<double>(poses.back().l));
        } else {
            size_t lo = 0, hi = poses.size() - 2;
            while (lo < hi) {
                size_t mid = lo + (hi - lo + 1) / 2;
                if (poses[mid].t <= u) {
                    lo = mid;
                } else {
                    hi = mid - 1;
                }
            }
            const Pose& A = poses[lo];
            const Pose& B = poses[lo + 1];

            double f = static_cast<double>(u - A.t) / static_cast<double>(B.t - A.t);
            x_lisse_raw = static_cast<double>(A.x) + f * static_cast<double>(B.x - A.x);

            double diff = static_cast<double>(B.l - A.l) + 540.0;
            double mod_diff = std::fmod(diff, 360.0);
            if (mod_diff < 0.0) {
                mod_diff += 360.0;
            }
            double e = mod_diff - 180.0;
            l_lisse_raw = wrap_angle_360(static_cast<double>(A.l) + f * e);
        }

        double x_brut_val = static_cast<double>(xb);
        if (has_prev) {
            max_saut_brut = std::max(max_saut_brut, std::fabs(x_brut_val - prev_x_brut));
            max_saut_lisse = std::max(max_saut_lisse, std::fabs(x_lisse_raw - prev_x_lisse));
        }
        prev_x_brut = x_brut_val;
        prev_x_lisse = x_lisse_raw;
        has_prev = true;

        std::cout << u << " BRUT " << xb << ' ' << lb
                  << " LISSE " << round_tenth(x_lisse_raw)
                  << ' ' << round_tenth(l_lisse_raw) << '\n';
    }

    std::cout << "SAUT_MAX BRUT " << round_tenth(max_saut_brut)
              << " LISSE " << round_tenth(max_saut_lisse) << '\n';

    return 0;
}#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose {
    long long t;
    long long x;
    long long l;
};

static double wrap_angle_360(double angle) {
    double res = std::fmod(angle, 360.0);
    if (res < 0.0) {
        res += 360.0;
    }
    if (res >= 360.0) {
        res -= 360.0;
    }
    return res;
}

static double round_tenth(double val) {
    double res = std::round(val * 10.0) / 10.0;
    if (res == 0.0) {
        res = 0.0;
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    std::vector<Pose> poses(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> poses[i].t >> poses[i].x >> poses[i].l;
    }

    int M;
    std::cin >> M;

    std::vector<long long> instants(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> instants[i];
    }

    double max_saut_brut = 0.0;
    double max_saut_lisse = 0.0;

    bool has_prev = false;
    double prev_x_brut = 0.0;
    double prev_x_lisse = 0.0;

    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < M; ++i) {
        long long u = instants[i];

        // BRUT : dernière pose avec t <= u, sinon première
        size_t idx_brut = 0;
        if (u < poses[0].t) {
            idx_brut = 0;
        } else {
            size_t lo = 0, hi = poses.size() - 1;
            while (lo < hi) {
                size_t mid = lo + (hi - lo + 1) / 2;
                if (poses[mid].t <= u) {
                    lo = mid;
                } else {
                    hi = mid - 1;
                }
            }
            idx_brut = lo;
        }

        long long xb = poses[idx_brut].x;
        long long lb = poses[idx_brut].l;

        // LISSE : interpolation linéaire sur x et chemin le plus court sur l
        double x_lisse_raw = 0.0;
        double l_lisse_raw = 0.0;

        if (u <= poses.front().t) {
            x_lisse_raw = static_cast<double>(poses.front().x);
            l_lisse_raw = wrap_angle_360(static_cast<double>(poses.front().l));
        } else if (u >= poses.back().t) {
            x_lisse_raw = static_cast<double>(poses.back().x);
            l_lisse_raw = wrap_angle_360(static_cast<double>(poses.back().l));
        } else {
            size_t lo = 0, hi = poses.size() - 2;
            while (lo < hi) {
                size_t mid = lo + (hi - lo + 1) / 2;
                if (poses[mid].t <= u) {
                    lo = mid;
                } else {
                    hi = mid - 1;
                }
            }
            const Pose& A = poses[lo];
            const Pose& B = poses[lo + 1];

            double f = static_cast<double>(u - A.t) / static_cast<double>(B.t - A.t);
            x_lisse_raw = static_cast<double>(A.x) + f * static_cast<double>(B.x - A.x);

            double diff = static_cast<double>(B.l - A.l) + 540.0;
            double mod_diff = std::fmod(diff, 360.0);
            if (mod_diff < 0.0) {
                mod_diff += 360.0;
            }
            double e = mod_diff - 180.0;
            l_lisse_raw = wrap_angle_360(static_cast<double>(A.l) + f * e);
        }

        double x_brut_val = static_cast<double>(xb);
        if (has_prev) {
            max_saut_brut = std::max(max_saut_brut, std::fabs(x_brut_val - prev_x_brut));
            max_saut_lisse = std::max(max_saut_lisse, std::fabs(x_lisse_raw - prev_x_lisse));
        }
        prev_x_brut = x_brut_val;
        prev_x_lisse = x_lisse_raw;
        has_prev = true;

        std::cout << u << " BRUT " << xb << ' ' << lb
                  << " LISSE " << round_tenth(x_lisse_raw)
                  << ' ' << round_tenth(l_lisse_raw) << '\n';
    }

    std::cout << "SAUT_MAX BRUT " << round_tenth(max_saut_brut)
              << " LISSE " << round_tenth(max_saut_lisse) << '\n';

    return 0;
}
