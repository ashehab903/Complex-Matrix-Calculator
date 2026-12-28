#include "determinant_inverse.h"
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 1) {

    string test = argv[1];

    if (test == "singular") {

        Matrix S(2, 2);

        S.setElement(0, 0, 1, 0);
        S.setElement(0, 1, 2, 0);
        S.setElement(1, 0, 2, 0);
        S.setElement(1, 1, 4, 0);

        cout << determinant(S).real() << endl;
        inverse(S).print();
    }

    else if (test == "det_error") {

        Matrix R(2, 3);
        determinant(R);
    }

    else if (test == "inv_error") {

        Matrix R(2, 3);
        inverse(R);
    }

    return 0;
}

    Matrix A(2, 2);

    A.setElement(0, 0, 1, 0);
    A.setElement(0, 1, -2.5, 0);
    A.setElement(1, 0, 4, 0);
    A.setElement(1, 1, 5.2, 0);

    cout << determinant(A).real() << endl;
    Matrix B = inverse(A);
    B.print();
    // Test 2: 1x1 Matrix

Matrix C(1, 1);
C.setElement(0, 0, 5, 0);

cout << determinant(C).real() << endl;
inverse(C).print();
// Test 3: Complex Matrix

Matrix D(2, 2);

D.setElement(0, 0, 1, 1);
D.setElement(0, 1, 1, 0);
D.setElement(1, 0, 0, 0);
D.setElement(1, 1, 2, 0);

complex<float> d = determinant(D);

cout << d.real() << "+" << d.imag() << "i" << endl;

inverse(D).print();
// Test 4: 3x3 Matrix

Matrix E(3, 3);

E.setElement(0, 0, 1, 0);
E.setElement(0, 1, 2, 0);
E.setElement(1, 1, 2, 0);
E.setElement(2, 2, 4, 0);

cout << determinant(E).real() << endl;
inverse(E).print();
// Test 5: 100x100 Matrix

static Matrix F(100, 100);

for (int i = 0; i < 100; i++) {
    F.setElement(i, i, 1, 0);
}

cout << determinant(F).real() << endl;

static Matrix G = inverse(F);

bool correct = true;

for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {

        if (abs(G.getReal(i, j) - (i == j ? 1 : 0)) > 1e-6f ||
            abs(G.getImag(i, j)) > 1e-6f) {
            correct = false;
        }
    }
}

if (correct) {
    cout << "100x100 Inverse: PASS" << endl;
}
else {
    cout << "100x100 Inverse: FAIL" << endl;
}
// Test 6: Near-singular Matrix

static Matrix H(2, 2);

H.setElement(0, 0, 1, 0);
H.setElement(0, 1, 1, 0);
H.setElement(1, 0, 1, 0);
H.setElement(1, 1, 1.0000005f, 0);

cout << determinant(H).real() << endl;
inverse(H).print();
    return 0;
}