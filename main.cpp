#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Считаем каждый вход в функцию, включая последний.
long long rec(int n, int& calls) {
    calls++;

    if (n <= 1) return 1;

    return n * rec(n - 1, calls);
}

// Последовательно умножаем числа от 2 до n.
long long iter(int n, int& mult) {
    long long result = 1;

    for (int i = 2; i <= n; i++) {
        result *= i;
        mult++;
    }

    return result;
}

// Возвращаем мантиссу, а степень записываем в power.
double stirling(int n, int& power) {
    const double pi = acos(-1.0);
    const double e = exp(1.0);

    double x = 0.5 * log10(2 * pi * n) + n * log10(n / e);

    power = (int)floor(x);

    return pow(10.0, x - power);
}

int main() {
    int n;
    string line, method;
    char extra;

    cout << "Введите n от 0 до 1000: ";
    getline(cin, line);

    istringstream input(line);

    if (!(input >> n) || (input >> extra) || n < 0 || n > 1000) {
        cout << "Ошибка. Нужно целое число от 0 до 1000.\n";
        return 1;
    }

    cout << "Метод (рекурсия, итерация, формула_стирлинга): ";
    getline(cin, method);

    if (method.empty()) method = "рекурсия";

    if (method != "рекурсия" && method != "итерация" &&
        method != "формула_стирлинга") {
        cout << "Ошибка. Неизвестный метод.\n";
        return 1;
    }

    int calls = 0, mult = 0, power = 0;
    long long result = 1;
    double mantissa = 0;
    bool approx = false;

    auto start = steady_clock::now();

    if (n <= 1) {
        result = 1;
    }
    else if (n > 20 || method == "формула_стирлинга") {
        approx = true;
        mantissa = stirling(n, power);
    }
    else if (method == "рекурсия") {
        result = rec(n, calls);
    }
    else {
        result = iter(n, mult);
    }

    auto finish = steady_clock::now();
    auto ms = duration_cast<milliseconds>(finish - start).count();

    cout << "Факториал: ";

    if (approx) {
        cout << fixed << setprecision(6) << mantissa << "e+"
             << power << " (приближенно, формула Стирлинга)\n";
    }
    else {
        cout << result << '\n';
    }

    cout << "Рекурсивных вызовов: " << calls << '\n';

    if (method == "итерация" && !approx) {
        cout << "Умножений: " << mult << '\n';
    }

    if (ms == 0)
        cout << "Время расчета: <1 мс\n";
    else
        cout << "Время расчета: " << ms << " мс\n";

    return 0;
}