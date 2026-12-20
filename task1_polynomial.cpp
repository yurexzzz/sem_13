// Задание 1. Значение полинома в точке: грубая сила и линейные алгоритмы.
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;

long long mults = 0; // счётчик умножений

// а) Грубая сила: каждая степень x считается заново.
double bruteForce(const vector<double>& a, double x) {
    double p = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        double power = 1;
        for (int j = 1; j <= i; j++) {
            power *= x;
            mults++;
        }
        p += a[i] * power;
        mults++;
    }
    return p;
}

// б) Идём от младшей степени и сохраняем предыдущую степень x.
double linear(const vector<double>& a, double x) {
    double p = a[0], power = 1;
    for (int i = 1; i < (int)a.size(); i++) {
        power *= x;
        p += a[i] * power;
        mults += 2;
    }
    return p;
}

// б) Схема Горнера: одно умножение на коэффициент.
double horner(const vector<double>& a, double x) {
    double p = a.back();
    for (int i = (int)a.size() - 2; i >= 0; i--) {
        p = p * x + a[i];
        mults++;
    }
    return p;
}

// Среднее время одного вызова в мс.
double timeMs(double (*f)(const vector<double>&, double),
              const vector<double>& a, double x, int repeats) {
    volatile double sink = 0;
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) sink = sink + f(a, x);
    chrono::duration<double, milli> t = chrono::steady_clock::now() - start;
    return t.count() / repeats;
}

int main() {
    // p(x) = 2x^3 - 6x^2 + 2x - 1, p(3) = 5
    vector<double> a = {-1, 2, -6, 2};
    printf("p(3) = %g %g %g\n", bruteForce(a, 3), linear(a, 3), horner(a, 3));

    printf("%6s %12s %9s %9s %11s %11s %11s\n", "n", "brute", "linear",
           "horner", "brute,ms", "linear,ms", "horner,ms");
    for (int n : {100, 1000, 10000, 20000}) {
        vector<double> c(n + 1);
        for (int i = 0; i <= n; i++) c[i] = i % 7 - 3;
        double x = 0.999;
        mults = 0;
        double r1 = bruteForce(c, x);
        long long m1 = mults;
        mults = 0;
        double r2 = linear(c, x);
        long long m2 = mults;
        mults = 0;
        double r3 = horner(c, x);
        long long m3 = mults;
        if (fabs(r1 - r2) > 1e-6 || fabs(r1 - r3) > 1e-6) {
            printf("Результаты не совпали\n");
            return 1;
        }
        double t1 = timeMs(bruteForce, c, x, n <= 1000 ? 100 : 3);
        double t2 = timeMs(linear, c, x, 1000);
        double t3 = timeMs(horner, c, x, 1000);
        printf("%6d %12lld %9lld %9lld %11.4f %11.4f %11.4f\n", n, m1, m2,
               m3, t1, t2, t3);
    }
    return 0;
}
