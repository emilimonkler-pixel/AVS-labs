#include <iostream>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

bool parseOctal(const string& s, long long& out) {
    if (s.empty()) return false;
    out = 0;
    for (char c : s) {
        if (c < '0' || c > '7') return false;
        int digit = c - '0';
        if (out > (LLONG_MAX - digit) / 8) return false;
        out = out * 8 + digit;
    }
    return true;
}

string decToOct(long long num) {
    if (num == 0) return "0";
    string res = "";
    while (num > 0) {
        res += char('0' + (num % 8));
        num /= 8;
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {
    string a, b;
    cout << "Введите первое восьмеричное число: ";
    cin >> a;
    cout << "Введите второе восьмеричное число: ";
    cin >> b;

    long long decA, decB;
    if (!parseOctal(a, decA) || !parseOctal(b, decB)) {
        cout << "Ошибка: введите корректные восьмеричные числа (цифры 0-7, не более 20 разрядов)." << endl;
        return 1;
    }

    if (decB != 0 && decA > LLONG_MAX / decB) {
        cout << "Умножение: ошибка (переполнение)." << endl;
    } else {
        cout << "Умножение (" << a << " * " << b << "): " << decToOct(decA * decB) << endl;
    }

    if (decB == 0) {
        cout << "Деление: ошибка (деление на ноль)." << endl;
    } else {
        cout << "Целочисленное деление (" << a << " / " << b << "): " << decToOct(decA / decB)
             << " (остаток: " << decToOct(decA % decB) << ")" << endl;
    }
    return 0;
}
