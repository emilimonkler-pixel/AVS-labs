#include <iostream>

using namespace std;

int main() {
    bool equivalent = true;
    cout << "A | B | C | Выражение 1 | Выражение 2\n";
    cout << "--+---+---+-------------+------------\n";

    for (int a = 1; a >= 0; --a) {
        for (int b = 1; b >= 0; --b) {
            for (int c = 1; c >= 0; --c) {
                int f1 = (!(a && b)) && (!c);
                int f2 = (!a) || b || (!c);

                if (f1 != f2) equivalent = false;

                cout << a << " | " << b << " | " << c << " |      " << f1 << "      |      " << f2 << "\n";
            }
        }
    }

    cout << "\nВысказывания " << (equivalent ? "ЭКВИВАЛЕНТНЫ" : "НЕ ЭКВИВАЛЕНТНЫ") << "\n";
    return 0;
}
