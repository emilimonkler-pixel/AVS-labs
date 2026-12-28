#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <cmath>

using namespace std;

char valToChar(int val) {
    if (val >= 0 && val <= 9) return '0' + val;
    return 'A' + (val - 10);
}

bool parseDecimal(const string& input, double& result) {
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
        if (!isdigit(static_cast<unsigned char>(c))) return false;
        wholeVal = wholeVal * 10 + (c - '0');
    }

    double fracVal = 0.0;
    double power = 0.1;
    for (char c : fracPart) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
        fracVal += (c - '0') * power;
        power *= 0.1;
    }

    result = wholeVal + fracVal;
    if (neg) result = -result;
    return true;
}

string decToBase(double num, int base, int precision = 8) {
    bool neg = num < 0;
    if (neg) num = -num;

    long long whole = static_cast<long long>(floor(num + 1e-12));
    double frac = num - whole;
    if (frac < 1e-12) frac = 0.0;

    string wholeStr = "";
    if (whole == 0) {
        wholeStr = "0";
    } else {
        while (whole > 0) {
            wholeStr += valToChar(whole % base);
            whole /= base;
        }
        reverse(wholeStr.begin(), wholeStr.end());
    }

    if (neg) wholeStr = "-" + wholeStr;
    if (frac == 0.0) return wholeStr;

    string fracStr = "";
    int count = 0;
    while (frac > 1e-9 && count < precision) {
        frac *= base;
        int digit = static_cast<int>(floor(frac + 1e-11));
        if (digit >= base) digit = base - 1;
        fracStr += valToChar(digit);
        frac -= digit;
        if (frac < 0.0) frac = 0.0;
        count++;
    }

    while (!fracStr.empty() && fracStr.back() == '0') {
        fracStr.pop_back();
    }

    if (fracStr.empty()) return wholeStr;
    return wholeStr + "," + fracStr;
}

int main() {
    string numStr;
    cout << "Введите десятичное число: ";
    cin >> numStr;

    double decNum = 0.0;
    if (!parseDecimal(numStr, decNum)) {
        cout << "Ошибка: число введено некорректно." << endl;
        return 1;
    }

    cout << "Двоичная (p=2): " << decToBase(decNum, 2) << endl;
    cout << "Восьмеричная (p=8): " << decToBase(decNum, 8) << endl;
    cout << "Шестнадцатеричная (p=16): " << decToBase(decNum, 16) << endl;
    return 0;
}
