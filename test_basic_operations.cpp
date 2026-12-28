// test_basic_operations.cpp
// Student 3 (ID: 2400187): add, subtract, transpose

#include <iostream>
#include <cmath>
#include "student3_ops.h"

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

    // 1) Transpose (PDF Example 3)
    static MatrixData T;
    if (!transposeMatrix(A, T) ||
        !nearlyEqual(T.data[0][0], {1.0f, 0.0f}) ||
        !nearlyEqual(T.data[0][1], {4.0f, 0.0f}) ||
        !nearlyEqual(T.data[1][0], {-2.5f, 0.0f}) ||
        !nearlyEqual(T.data[1][1], {5.2f, 0.0f})) {
        cout << "FAIL: Transpose" << endl;
        return 1;
    }

    // 2) Add test with complex numbers
    static MatrixData B, sum;
    B = A;
    B.data[0][0] = {2.0f, 1.0f};
    if (!addMatrix(A, B, sum) || !nearlyEqual(sum.data[0][0], {3.0f, 1.0f})) {
        cout << "FAIL: Add (Complex)" << endl;
        return 1;
    }

    // 3) Subtract test with complex numbers
    static MatrixData diff;
    if (!subtractMatrix(A, B, diff) || !nearlyEqual(diff.data[0][0], {-1.0f, -1.0f})) {
        cout << "FAIL: Subtract (Complex)" << endl;
        return 1;
    }

    // 4) ERROR check: different sizes
    static MatrixData C;
    C.rows = 3; C.cols = 2;
    if (addMatrix(A, C, sum) || subtractMatrix(A, C, diff)) {
        cout << "FAIL: Size check" << endl;
        return 1;
    }

    cout << "Student 3 (2400187) Tests: PASS" << endl;
    return 0;
}
