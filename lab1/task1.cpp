#include <iostream>
#include <string>
#include <cctype>
#include <climits>

using namespace std;

int charToVal(char c) {
    c = toupper(static_cast<unsigned char>(c));
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

int main() {
    string baseStr, numStr;
    cout << "Введите основание системы счисления (2..36): ";
    cin >> baseStr;
    cout << "Введите число: ";
    cin >> numStr;

    if (baseStr.empty() || baseStr.length() > 2) {
        cout << "Ошибка: основание должно быть числом от 2 до 36." << endl;
        return 1;
    }
    for (char c : baseStr) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            cout << "Ошибка: основание должно быть целым положительным числом." << endl;
            return 1;
        }
    }
    int base = stoi(baseStr);
    if (base < 2 || base > 36) {
        cout << "Ошибка: основание должно быть от 2 до 36." << endl;
        return 1;
    }

    long long decimalValue = 0;
    for (char c : numStr) {
        int val = charToVal(c);
        if (val == -1 || val >= base) {
            cout << "Ошибка: символ '" << c << "' не входит в алфавит системы с основанием " << base << "." << endl;
            return 1;
        }
        if (decimalValue > (LLONG_MAX - val) / base) {
            cout << "Ошибка: введенное число слишком большое." << endl;
            return 1;
        }
        decimalValue = decimalValue * base + val;
    }

    cout << "Десятичное число: " << decimalValue << endl;
    return 0;
}
