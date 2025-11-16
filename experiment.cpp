#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>

struct Circle {
    double xc;
    double yc;
    double radSquared; 
};

Circle crcls[3];

bool isInside(double x, double y) {
    for (int i = 0; i < 3; ++i) {
        const Circle& c = crcls[i];
        double xd = x - c.xc;
        double yd = y - c.yc;
        double d2 = xd * xd + yd * yd;
        if (d2 > c.radSquared) {
            return false;
        }
    }
    return true;
}

double ocenkaArea(double xmin, double xmax, double ymin, double ymax, int primeri, std::mt19937_64& rng) {
    std::uniform_real_distribution<double> xdist(xmin, xmax);
    std::uniform_real_distribution<double> ydist(ymin, ymax);
    int ins = 0;
    for (int i = 0; i < primeri; ++i) {
        double x = xdist(rng);
        double y = ydist(rng);
        if (isInside(x, y)) {
            ++ins;
        }
    }
    double srec = (xmax - xmin) * (ymax - ymin);
    double ratio = static_cast<double>(ins) / static_cast<double>(primeri);
    return ratio * srec;
}

struct Rect {
    double xmin;
    double xmax;
    double ymin;
    double ymax;
    const char* name;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    double r2_1 = 1.0 * 1.0;
    double r2_23 = (std::sqrt(5.0) / 2.0) * (std::sqrt(5.0) / 2.0); // = 5/4
    crcls[0] = Circle{1.0, 1.0, r2_1};
    crcls[1] = Circle{1.5, 2.0, r2_23};
    crcls[2] = Circle{2.0, 1.5, r2_23};
    const double pi = std::acos(-1.0);
    const double sExact = 0.25 * pi + 1.25 * std::asin(0.8) - 1.0;
    Rect rects[2] = {{0.0, 3.2, 0.0, 3.2, "wide"}, {1.0, 2.0, 1.0, 2.0, "narrow"}};
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "n,rect,estimate,abs_err,rel_err\n";
    for (int rid = 0; rid < 2; ++rid) {
        const Rect& r = rects[rid];
        for (int n = 100; n <= 100000; n += 500) {
            std::uint64_t seed = 1234567u + static_cast<std::uint64_t>(rid) * 1000000u + static_cast<std::uint64_t>(n);
            std::mt19937_64 rng(seed);
            double est = ocenkaArea(r.xmin, r.xmax, r.ymin, r.ymax, n, rng);
            double abs_err = std::fabs(est - sExact);
            double rel_err = abs_err / sExact;
            std::cout << n << ',' << r.name << ',' << est << ',' << abs_err << ',' << rel_err << '\n';
        }
    }
    return 0;
}