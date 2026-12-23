#include <iostream>
#include <cstdio>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <chrono>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#else
#include <clocale>
#endif

using namespace std;
using namespace std::chrono;

// Рекурсивное вычисление факториала
long long rec(int n, int& calls) {
    calls++;

    if (n <= 1) return 1;

    return n * rec(n - 1, calls);
}

// Итеративное вычисление факториала
long long iter(int n, int& mult) {
    long long result = 1;

    for (int i = 2; i <= n; i++) {
        result *= i;
        mult++;
    }

    return result;
}

// Формула Стирлинга
double stirling(int n, int& power) {
    const double pi = acos(-1.0);
    const double e = exp(1.0);

    double x = 0.5 * log10(2 * pi * n)
             + n * log10(n / e);

    power = (int)floor(x);

    return pow(10.0, x - power);
}

int main() {

    // Настройка русского языка
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
#else
    std::setlocale(LC_CTYPE, "");
#endif

    int n;
    wstring line, method;
    wchar_t extra;

    // Ввод числа
    wcout << L"Введите n от 0 до 1000: ";
    getline(wcin, line);

    wistringstream input(line);

    // Проверка правильности ввода
    if (!(input >> n) || (input >> extra)
        || n < 0 || n > 1000) {

        wcout << L"Ошибка. Нужно целое число от 0 до 1000.\n";
        return 1;
    }

    // Выбор метода вычисления
    wcout << L"1 - рекурсия (Enter)\n"
          << L"2 - итерация\n"
          << L"3 - формула_стирлинга\n"
          << L"Введите номер или название метода: ";

    getline(wcin, method);

    if (method.empty() || method == L"1")
        method = L"рекурсия";

    if (method == L"2")
        method = L"итерация";

    if (method == L"3")
        method = L"формула_стирлинга";

    // Проверка выбранного метода
    if (method != L"рекурсия"
        && method != L"итерация"
        && method != L"формула_стирлинга") {

        wcout << L"Ошибка. Введите 1, 2, 3 или название метода.\n";
        return 1;
    }

    // Объявление переменных
    int calls = 0;
    int mult = 0;
    int power = 0;

    long long result = 1;
    double mantissa = 0;
    bool approx = false;

    // Начало измерения времени
    auto start = steady_clock::now();

    // Вычисление факториала
    if (n <= 1) {
        result = 1;
    }
    else if (n > 20 || method == L"формула_стирлинга") {
        approx = true;
        mantissa = stirling(n, power);
    }
    else if (method == L"рекурсия") {
        result = rec(n, calls);
    }
    else {
        result = iter(n, mult);
    }

    // Окончание измерения времени
    auto finish = steady_clock::now();

    auto ms = duration_cast<milliseconds>
              (finish - start).count();

    // Вывод результата
    wcout << L"Факториал: ";

    if (approx) {
        wcout << fixed << setprecision(6)
              << mantissa << L"e+"
              << power
              << L" (приближенно, формула Стирлинга)\n";
    }
    else {
        wcout << result << L'\n';
    }

    // Вывод количества вызовов
    wcout << L"Рекурсивных вызовов: "
          << calls << L'\n';

    // Вывод количества умножений
    if (method == L"итерация" && !approx) {
        wcout << L"Умножений: "
              << mult << L'\n';
    }

    // Вывод времени расчета
    if (ms == 0) {
        wcout << L"Время расчета: <1 мс\n";
    }
    else {
        wcout << L"Время расчета: "
              << ms << L" мс\n";
    }

    return 0;
}