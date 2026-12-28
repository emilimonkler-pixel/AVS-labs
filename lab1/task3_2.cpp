#include <iostream>
#include <string>

using namespace std;

int main() {
    string octStr;
    cout << "Введите восьмеричное число: ";
    cin >> octStr;

    string octToBin[8] = {"000", "001", "010", "011", "100", "101", "110", "111"};
    string binResult = "";

    for (char c : octStr) {
        if (c < '0' || c > '7') {
            cout << "Ошибка: символ '" << c << "' не является восьмеричной цифрой (0-7)." << endl;
            return 1;
        }
        binResult += octToBin[c - '0'];
    }

    size_t firstOne = binResult.find_first_not_of('0');
    if (firstOne != string::npos) {
        binResult = binResult.substr(firstOne);
    } else {
        binResult = "0";
    }

    cout << "Двоичное число: " << binResult << endl;
    return 0;
}
