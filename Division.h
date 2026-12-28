#pragma once
#include "matrix_convert.h"
#include "student4_mul_power.h"
#include "determinant_inverse.h"

// A / B = A * inverse(B)
inline Matrix divideMatrices(const Matrix& A, const Matrix& B) {
    if (B.getRows() != B.getCols() || A.getCols() != B.getRows()) {
        cout << "ERROR" << endl;
        exit(0);
    }

    static MatrixData a, bInv, result;   // static: too large for the stack
    toData(A, a);
    toData(inverse(B), bInv);            // inverse() prints ERROR if singular

    if (!multiplyMatrix(a, bInv, result)) {
        cout << "ERROR" << endl;
        exit(0);
    }
    return toMatrix(result);
}
