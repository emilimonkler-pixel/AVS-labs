#include <iostream>

using namespace std;

int main() {
    int x = 1;

    bool p1 = x < 5;
    bool p2 = x < 3;
    bool p3 = x < 2;
    bool p4 = x < 1;

    bool res = ((!p1) || p2) && ((!p3) || p4);

    cout << "При X = " << x << ":\n";
    cout << "(X < 5) = " << p1 << ", ~(X < 5) = " << !p1 << "\n";
    cout << "(X < 3) = " << p2 << "\n";
    cout << "(X < 2) = " << p3 << ", ~(X < 2) = " << !p3 << "\n";
    cout << "(X < 1) = " << p4 << "\n";
    cout << "Итоговое значение высказывания: " << (res ? "ИСТИНА (1)" : "ЛОЖЬ (0)") << "\n";

    return 0;
}
