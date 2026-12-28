// test_multiplication_power.cpp
// Student 4 (ID: 2400203): multiply, power

#include <iostream>
#include <cmath>
#include "student4_mul_power.h"

using namespace std;

bool nearlyEqual(Complex a, Complex b, float eps = 1e-3f) {
    return fabs(a.real() - b.real()) < eps && fabs(a.imag() - b.imag()) < eps;
}

int main() {
    // A = [1 -2.5; 4 5.2]
    static MatrixData A;
    A.rows = 2; A.cols = 2;
    A.data[0][0] = {1.0f, 0.0f};    A.data[0][1] = {-2.5f, 0.0f};
    A.data[1][0] = {4.0f, 0.0f};    A.data[1][1] = {5.2f, 0.0f};

    static MatrixData prod, C;
    C.rows = 3; C.cols = 2;
    // 1) Multiply error check: incompatible dimensions (2x2 * 3x2)
    if (multiplyMatrix(A, C, prod)) {
        cout << "FAIL: Multiply size check" << endl;
        return 1;
    }

    // 2) Multiply values: A * A -> [-9 -15.5; 24.8 17.04]
    if (!multiplyMatrix(A, A, prod) ||
        !nearlyEqual(prod.data[0][0], {-9.0f, 0.0f}) ||
        !nearlyEqual(prod.data[0][1], {-15.5f, 0.0f}) ||
        !nearlyEqual(prod.data[1][0], {24.8f, 0.0f}) ||
        !nearlyEqual(prod.data[1][1], {17.04f, 0.0f})) {
        cout << "FAIL: Multiply" << endl;
        return 1;
    }

    // 3) Power ^ 2 (PDF Example 2) -> [-9 -15.5; 24.8 17.04]
    static MatrixData pw;
    if (!powerMatrix(A, 2, pw) ||
        !nearlyEqual(pw.data[0][0], {-9.0f, 0.0f}) ||
        !nearlyEqual(pw.data[0][1], {-15.5f, 0.0f}) ||
        !nearlyEqual(pw.data[1][0], {24.8f, 0.0f}) ||
        !nearlyEqual(pw.data[1][1], {17.04f, 0.0f})) {
        cout << "FAIL: Power" << endl;
        return 1;
    }

    // 4) ERROR check: non-positive power
    static MatrixData badPw;
    if (powerMatrix(A, 0, badPw)) {
        cout << "FAIL: Power error check" << endl;
        return 1;
    }

    // 5) Complex: (i*I) ^ 2 = -I
    static MatrixData Z, z2;
    Z.rows = Z.cols = 2;
    Z.data[0][0] = Z.data[1][1] = {0.0f, 1.0f};
    if (!powerMatrix(Z, 2, z2) || !nearlyEqual(z2.data[0][0], {-1.0f, 0.0f})) {
        cout << "FAIL: Complex power" << endl;
        return 1;
    }

    // 10) ERROR check: non-square power
    if (powerMatrix(C, 2, z2)) {
        cout << "FAIL: Non-square power" << endl;
        return 1;
    }

    cout << "Student 4 (2400203) Tests: PASS" << endl;
    return 0;
}
