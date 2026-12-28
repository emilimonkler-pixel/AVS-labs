#include <iostream>

using namespace std;

int main() {
    cout << "A | B | ~A | ~B | ~A|B | ~B|~A | F(A,B)\n";
    cout << "--+---+----+----+------+-------+-------\n";

    for (int a = 1; a >= 0; --a) {
        for (int b = 1; b >= 0; --b) {
            int not_a = !a;
            int not_b = !b;
            int left = not_a || b;
            int right = not_b || not_a;
            int f = left && right;

            cout << a << " | " << b << " |  " << not_a << " |  " << not_b
                 << " |  " << left << "   |   " << right
                 << "   |   " << f << "\n";
        }
    }

    return 0;
}
