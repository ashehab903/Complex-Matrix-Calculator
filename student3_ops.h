#ifndef STUDENT3_OPS_H
#define STUDENT3_OPS_H

// Student 3 - ID: 2400187
// Functions: addMatrix, subtractMatrix, transposeMatrix

#include "matrix_data.h"

// Adds two matrices of identical dimensions (A + B)
inline bool addMatrix(const MatrixData& A, const MatrixData& B, MatrixData& result) {
    if (A.rows <= 0 || A.cols <= 0 || A.rows > MAX_N || A.cols > MAX_N) return false;
    if (A.rows != B.rows || A.cols != B.cols) return false;

    result.rows = A.rows;
    result.cols = A.cols;
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.cols; ++j) {
            result.data[i][j] = A.data[i][j] + B.data[i][j];
        }
    }
    return true;
}

// Subtracts matrix B from matrix A (A - B)
inline bool subtractMatrix(const MatrixData& A, const MatrixData& B, MatrixData& result) {
    if (A.rows <= 0 || A.cols <= 0 || A.rows > MAX_N || A.cols > MAX_N) return false;
    if (A.rows != B.rows || A.cols != B.cols) return false;

    result.rows = A.rows;
    result.cols = A.cols;
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.cols; ++j) {
            result.data[i][j] = A.data[i][j] - B.data[i][j];
        }
    }
    return true;
}

// Computes the transpose of matrix A (A^T)
inline bool transposeMatrix(const MatrixData& A, MatrixData& result) {
    if (A.rows <= 0 || A.cols <= 0 || A.rows > MAX_N || A.cols > MAX_N) return false;

    static MatrixData out; // so result may be the same object as A
    out.rows = A.cols;
    out.cols = A.rows;
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.cols; ++j) {
            out.data[j][i] = A.data[i][j];
        }
    }
    result = out;
    return true;
}

#endif // STUDENT3_OPS_H
