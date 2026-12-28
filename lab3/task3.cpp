#include <iostream>

using namespace std;

int main() {
    bool identical = true;
    cout << "A | B | Исходное D | Упрощённое (~A | B)\n";
    cout << "--+---+------------+--------------------\n";

    for (int a = 1; a >= 0; --a) {
        for (int b = 1; b >= 0; --b) {
            int orig = (!a) || b || (!((!b) || a)) || (a && b);
            int simp = (!a) || b;

            if (orig != simp) identical = false;

            cout << a << " | " << b << " |     " << orig << "      |         " << simp << "\n";
        }
    }

    cout << "\nРезультат упрощения D = ~A v B: " << (identical ? "ВЕРНО" : "ОШИБКА") << "\n";
    return 0;
}
