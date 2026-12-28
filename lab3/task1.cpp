#include <iostream>

using namespace std;

int main() {
    cout << "A | B | A|B | ~B | A&~B | ~(A&~B) | (A|B)<->~(A&~B) | C\n";
    cout << "--+---+-----+----+------+---------+-----------------+--\n";

    for (int a = 1; a >= 0; --a) {
        for (int b = 1; b >= 0; --b) {
            int or_ab = a || b;
            int not_b = !b;
            int and_a_nb = a && not_b;
            int not_and = !and_a_nb;
            int eq = (or_ab == not_and);
            int c = eq ^ b;

            cout << a << " | " << b << " |  " << or_ab << "  |  " << not_b
                 << " |  " << and_a_nb << "   |    " << not_and
                 << "    |        " << eq << "        | " << c << "\n";
        }
    }

    return 0;
}
