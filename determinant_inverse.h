#pragma once
#include "Matrix.h"
#include <complex>
#include <limits>
using namespace std;

inline complex<float> determinant(const Matrix& A) {

    int n = A.getRows();

    if (n != A.getCols() || n == 0) {
        cout << "ERROR" << endl;
        exit(0);
        
    }
    complex<double> mat[100][100];

for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        mat[i][j] = complex<double>(A.getReal(i, j), A.getImag(i, j));
    }
}

    complex<double> det = 1;

for (int i = 0; i < n; i++) {

    int pivot = i;

    for (int j = i + 1; j < n; j++) {
        if (abs(mat[j][i]) > abs(mat[pivot][i])) {
            pivot = j;
        }
    }

    double columnScale = 0;;

for (int j = 0; j < n; j++) {
    double value = abs(complex<double>(A.getReal(j, i), A.getImag(j, i)));

    if (value > columnScale) {
        columnScale = value;
    }
}

if (abs(mat[pivot][i]) <=
    8 * n * numeric_limits<double>::epsilon() * columnScale) {
    return 0;
}

if (pivot != i) {
    for (int j = 0; j < n; j++) {
        complex<double> temp = mat[i][j];
        mat[i][j] = mat[pivot][j];
        mat[pivot][j] = temp;
    }

    det = -det;
}
det = det * mat[i][i];

for (int j = i + 1; j < n; j++) {

    complex<double> factor = mat[j][i] / mat[i][i];

    for (int k = i; k < n; k++) {
        mat[j][k] = mat[j][k] - factor * mat[i][k];
    }
}
}
return complex<float>(det);
}

inline Matrix inverse(const Matrix& A) {

    int n = A.getRows();

    if (n != A.getCols() || n == 0) {
        cout << "ERROR" << endl;
        exit(0);
    }

    complex<double> mat[100][200];

    for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {

        mat[i][j] = complex<double>(A.getReal(i, j), A.getImag(i, j));

        if (i == j) {
            mat[i][j + n] = 1;
        }
        else {
            mat[i][j + n] = 0;
        }
    }
}

for (int i = 0; i < n; i++) {

    int pivot = i;

    for (int j = i + 1; j < n; j++) {
        if (abs(mat[j][i]) > abs(mat[pivot][i])) {
            pivot = j;
        }
    }

    double columnScale = 0;

    for (int j = 0; j < n; j++) {
        double value = abs(complex<double>(A.getReal(j, i), A.getImag(j, i)));

        if (value > columnScale) {
            columnScale = value;
        }
    }

    if (abs(mat[pivot][i]) <=
    8 * n * numeric_limits<double>::epsilon() * columnScale) {
        cout << "ERROR" << endl;
        exit(0);
    }

    if (pivot != i) {
        for (int j = 0; j < 2 * n; j++) {
            complex<double> temp = mat[i][j];
            mat[i][j] = mat[pivot][j];
            mat[pivot][j] = temp;
        }
    }

    complex<double> pivotValue = mat[i][i];

for (int j = 0; j < 2 * n; j++) {
    mat[i][j] = mat[i][j] / pivotValue;
}

for (int j = 0; j < n; j++) {

    if (j != i) {

        complex<double> factor = mat[j][i];

        for (int k = 0; k < 2 * n; k++) {
            mat[j][k] = mat[j][k] - factor * mat[i][k];
        }
    }
}
}
Matrix result(n, n);

for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {

        result.setElement(i, j, mat[i][j + n].real(),
                               mat[i][j + n].imag());
    }
}

return result;
}