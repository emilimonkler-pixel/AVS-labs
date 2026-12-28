#include <iostream>
#include <string>

using namespace std;

int main() {
    string binStr;
    cout << "Введите двоичное число: ";
    cin >> binStr;

    for (char c : binStr) {
        if (c != '0' && c != '1') {
            cout << "Ошибка: двоичное число может содержать только символы '0' и '1'." << endl;
            return 1;
        }
    }

    size_t firstBinNonZero = binStr.find_first_not_of('0');
    string cleanBin = (firstBinNonZero != string::npos) ? binStr.substr(firstBinNonZero) : "0";

    string padded = cleanBin;
    while (padded.length() % 4 != 0) {
        padded = "0" + padded;
    }

    string hexChars = "0123456789ABCDEF";
    string hexResult = "";

    for (size_t i = 0; i < padded.length(); i += 4) {
        int val = (padded[i] - '0') * 8 +
                  (padded[i + 1] - '0') * 4 +
                  (padded[i + 2] - '0') * 2 +
                  (padded[i + 3] - '0') * 1;
        hexResult += hexChars[val];
    }

    cout << "Шестнадцатеричное представление: " << hexResult << endl;
    cout << "Двоичное представление: " << cleanBin << endl;
    return 0;
}
