#include <iostream>

using namespace std;

int main() {
    int a = 1;
    int b = 5;
    int h = 1;
    int sum = 0;

    for (int x = a; x <= b; x += h) {
        int y = 3 * x - 6;
        sum += y;
    }

    cout << "Result: " << sum << endl;
    return 0;
}
