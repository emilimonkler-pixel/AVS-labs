#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <climits>

using namespace std;

char valToChar(int val) {
    if (val >= 0 && val <= 9) return '0' + val;
    return 'A' + (val - 10);
}

int main() {
    string decStr, baseStr;
    cout << "Введите десятичное число: ";
    cin >> decStr;
    cout << "Введите целевое основание (2..36): ";
    cin >> baseStr;

    long long num = 0;
    for (char c : decStr) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            cout << "Ошибка: исходное число должно содержать только цифры 0-9." << endl;
            return 1;
        }
        int digit = c - '0';
        if (num > (LLONG_MAX - digit) / 10) {
            cout << "Ошибка: введенное число слишком большое." << endl;
            return 1;
        }
        num = num * 10 + digit;
    }

    if (baseStr.empty() || baseStr.length() > 2) {
        cout << "Ошибка: основание должно быть числом от 2 до 36." << endl;
        return 1;
    }
    for (char c : baseStr) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            cout << "Ошибка: основание должно быть числом." << endl;
            return 1;
        }
    }
    int base = stoi(baseStr);
    if (base < 2 || base > 36) {
        cout << "Ошибка: основание должно быть от 2 до 36." << endl;
        return 1;
    }

    if (num == 0) {
        cout << "Результат: 0" << endl;
        return 0;
    }

    string result = "";
    while (num > 0) {
        int rem = num % base;
        result += valToChar(rem);
        num /= base;
    }
    reverse(result.begin(), result.end());

    cout << "Результат в системе с основанием " << base << ": " << result << endl;
    return 0;
}
