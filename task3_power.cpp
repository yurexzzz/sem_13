// Задание 3. Вычисление a^n грубой силой и декомпозицией.
#include <chrono>
#include <cmath>
#include <cstdio>
#include <initializer_list>
using namespace std;

long long mults = 0;

// Грубая сила: n - 1 умножений.
double bruteForce(double a, int n) {
    double result = a;
    for (int i = 2; i <= n; i++) {
        result *= a;
        mults++;
    }
    return result;
}

// Декомпозиция: a^n = a^(n/2) * a^(n - n/2), обе части решаются отдельно.
double divide(double a, int n) {
    if (n == 1) return a;
    double left = divide(a, n / 2);
    double right = divide(a, n - n / 2);
    mults++;
    return left * right;
}

// То же деление пополам, но одинаковая половина считается один раз.
double divideFast(double a, int n) {
    if (n == 1) return a;
    double half = divideFast(a, n / 2);
    mults++;
    if (n % 2 == 0) return half * half;
    mults++;
    return half * half * a;
}

double timeNs(double (*f)(double, int), double a, int n, int repeats) {
    volatile double sink = 0;
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; i++) sink = sink + f(a, n);
    chrono::duration<double, nano> t = chrono::steady_clock::now() - start;
    return t.count() / repeats;
}

int main() {
    printf("2^10 = %g %g %g\n", bruteForce(2, 10), divide(2, 10),
           divideFast(2, 10));
    printf("%8s %9s %9s %6s %12s %12s %9s\n", "n", "brute", "divide",
           "fast", "brute,ns", "divide,ns", "fast,ns");
    for (int n : {1, 2, 15, 16, 1000, 10000, 100000, 1000000}) {
        double a = 1.000001;
        mults = 0;
        double r1 = bruteForce(a, n);
        long long m1 = mults;
        mults = 0;
        double r2 = divide(a, n);
        long long m2 = mults;
        mults = 0;
        double r3 = divideFast(a, n);
        long long m3 = mults;
        double right = pow(a, n);
        if (fabs(r1 - right) > 1e-8 || fabs(r2 - right) > 1e-8 ||
            fabs(r3 - right) > 1e-8) {
            printf("Результаты не совпали\n");
            return 1;
        }
        int rep = n <= 1000 ? 10000 : 20;
        double t1 = timeNs(bruteForce, a, n, rep);
        double t2 = timeNs(divide, a, n, rep);
        double t3 = timeNs(divideFast, a, n, 100000);
        printf("%8d %9lld %9lld %6lld %12.1f %12.1f %9.1f\n", n, m1, m2, m3,
               t1, t2, t3);
    }
    return 0;
}
