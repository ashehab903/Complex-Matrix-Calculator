#pragma once
#include "Matrix.h"
#include "matrix_data.h"

// Matrix (class) -> MatrixData (struct)
inline void toData(const Matrix& M, MatrixData& d) {
    d.rows = M.getRows();
    d.cols = M.getCols();
    for (int i = 0; i < d.rows; i++)
        for (int j = 0; j < d.cols; j++)
            d.data[i][j] = Complex(M.getReal(i, j), M.getImag(i, j));
}

// MatrixData (struct) -> Matrix (class)
inline Matrix toMatrix(const MatrixData& d) {
    Matrix M(d.rows, d.cols);
    for (int i = 0; i < d.rows; i++)
        for (int j = 0; j < d.cols; j++)
            M.setElement(i, j, d.data[i][j].real(), d.data[i][j].imag());
    return M;
}
