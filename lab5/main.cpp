#include <iostream>

using namespace std;

int main() {
    int A = 1, B = 2, C = 3, D = 5;
    int testX[2] = {16, 4};

    for (int X : testX) {
        int Y;
        if (X >= 10) {
            Y = A * X + 7 * B;
        } else {
            Y = C * X - 4 * D;
        }
        cout << "При X = " << X << " -> Result: " << Y << endl;
    }

    return 0;
}
