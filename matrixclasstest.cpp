#include <iostream> //2400102
#include "Matrix.h"
using namespace std;

int main() {
    Matrix m(2, 2);
    m.setElement(0, 0, 3, 4);
    m.setElement(0, 1, -2.5, 0);
    m.setElement(1, 0, 0, -1);
    m.setElement(1, 1, 5, 0);

    cout << "Expected: [3+4i -2.5;-i 5]" << endl;
    cout << "Actual:   ";
    m.print();

    if (m.getRows() == 2 && m.getCols() == 2 && m.getReal(0, 0) == 3 && m.getImag(0, 0) == 4) {
        cout << "PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    cout << "Testing error case:" << endl;
    m.getReal(5, 5);
    return 0;
}