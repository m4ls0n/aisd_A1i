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

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    for (int i = 0; i < 3; ++i) {
        double x;
        double y;
        double r;
        std::cin >> x >> y >> r;
        crcls[i].xc = x;
        crcls[i].yc = y;
        crcls[i].radSquared = r * r;
    }
    double xmin = crcls[0].xc - std::sqrt(crcls[0].radSquared);
    double xmax = crcls[0].xc + std::sqrt(crcls[0].radSquared);
    double ymin = crcls[0].yc - std::sqrt(crcls[0].radSquared);
    double ymax = crcls[0].yc + std::sqrt(crcls[0].radSquared);
    for (int i = 1; i < 3; ++i) {
        double r = std::sqrt(crcls[i].radSquared);
        double lx = crcls[i].xc - r;
        double rx = crcls[i].xc + r;
        double ly = crcls[i].yc - r;
        double ry = crcls[i].yc + r;
        if (lx < xmin) {
            xmin = lx;
        }
        if (rx > xmax) {
            xmax = rx;
        }
        if (ly < ymin) {
            ymin = ly;
        }
        if (ry > ymax) {
            ymax = ry;
        }
    }
    double srec = (xmax - xmin) * (ymax - ymin);
    if (srec <= 0.0) {
        std::cout << std::fixed << std::setprecision(10) << 0.0 << '\n';
        return 0;
    }
    const double targsigma = 0.0035;
    double required = srec * srec / (4.0 * targsigma * targsigma);
    int primeri = static_cast<int>(required);
    if (primeri < 200000) {
        primeri = 200000;
    }
    if (primeri > 3000000) {
        primeri = 3000000; 
    }
    std::mt19937_64 rng(1234567);
    double area = ocenkaArea(xmin, xmax, ymin, ymax, primeri, rng);
    std::cout.setf(std::ios::fixed);
    std::cout << std::setprecision(10) << area << '\n';
    return 0;
}