#include <iostream>
#include <string>
#include <cctype>
#include <iomanip>

using namespace std;

int charToVal(char c) {
    c = toupper(static_cast<unsigned char>(c));
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

bool baseToDec(const string& input, int base, double& result) {
    if (input.empty()) return false;

    string s = input;
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        s = s.substr(1);
    }
    if (s.empty()) return false;

    size_t sepPos = s.find_first_of(".,");
    string wholePart = (sepPos == string::npos) ? s : s.substr(0, sepPos);
    string fracPart = (sepPos == string::npos) ? "" : s.substr(sepPos + 1);

    if (fracPart.find_first_of(".,") != string::npos) return false;
    if (wholePart.empty() && fracPart.empty()) return false;

    double wholeVal = 0.0;
    for (char c : wholePart) {
        int val = charToVal(c);
        if (val == -1 || val >= base) return false;
        wholeVal = wholeVal * base + val;
    }

    double fracVal = 0.0;
    double power = 1.0 / base;
    for (char c : fracPart) {
        int val = charToVal(c);
        if (val == -1 || val >= base) return false;
        fracVal += val * power;
        power /= base;
    }

    result = wholeVal + fracVal;
    if (neg) result = -result;
    return true;
}

int main() {
    string baseStr, numStr;
    cout << "Введите основание исходной системы счисления (2..36): ";
    cin >> baseStr;
    cout << "Введите число: ";
    cin >> numStr;

    if (baseStr.empty() || baseStr.length() > 2) {
        cout << "Ошибка: основание должно быть числом от 2 до 36." << endl;
        return 1;
    }
    for (char c : baseStr) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            cout << "Ошибка: основание должно быть целым числом." << endl;
            return 1;
        }
    }
    int base = stoi(baseStr);
    if (base < 2 || base > 36) {
        cout << "Ошибка: основание должно быть от 2 до 36." << endl;
        return 1;
    }

    double res = 0.0;
    if (!baseToDec(numStr, base, res)) {
        cout << "Ошибка: число содержит символы, не входящие в алфавит системы с основанием " << base << "." << endl;
        return 1;
    }

    cout << "Десятичное число: " << setprecision(12) << res << endl;
    return 0;
}
