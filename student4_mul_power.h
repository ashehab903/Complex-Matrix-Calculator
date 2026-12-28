#ifndef STUDENT4_MUL_POWER_H
#define STUDENT4_MUL_POWER_H

// Student 4 - ID: 2400203
// Functions: multiplyMatrix, powerMatrix

#include "matrix_data.h"

// Multiplies matrix A by matrix B (A * B), requires A.cols == B.rows
inline bool multiplyMatrix(const MatrixData& A, const MatrixData& B, MatrixData& result) {
    if (A.rows <= 0 || A.cols <= 0 || B.rows <= 0 || B.cols <= 0) return false;
    if (A.rows > MAX_N || A.cols > MAX_N || B.rows > MAX_N || B.cols > MAX_N) return false;
    if (A.cols != B.rows) return false;

    static MatrixData out; // so result may be the same object as A or B
    out.rows = A.rows;
    out.cols = B.cols;
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < B.cols; ++j) {
            Complex sum(0.0f, 0.0f);
            for (int k = 0; k < A.cols; ++k) {
                sum += A.data[i][k] * B.data[k][j];
            }
            out.data[i][j] = sum;
        }
    }
    result = out;
    return true;
}

// Raises square matrix A to a positive integer exponent using binary exponentiation
inline bool powerMatrix(const MatrixData& A, int exponent, MatrixData& result) {
    if (A.rows <= 0 || A.cols <= 0 || A.rows != A.cols || exponent < 1) return false;

    int n = A.rows;
    static MatrixData base, acc, temp;
    base = A;
    acc.rows = n;
    acc.cols = n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            acc.data[i][j] = (i == j) ? Complex(1.0f, 0.0f) : Complex(0.0f, 0.0f);

    int expCopy = exponent;
    while (expCopy > 0) {
        if (expCopy % 2 == 1) {
            if (!multiplyMatrix(acc, base, temp)) return false;
            acc = temp;
        }
        expCopy /= 2;
        if (expCopy > 0) {
            if (!multiplyMatrix(base, base, temp)) return false;
            base = temp;
        }
    }

    result = acc;
    return true;
}

#endif // STUDENT4_MUL_POWER_H
