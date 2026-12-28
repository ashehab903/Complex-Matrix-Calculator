#pragma once
#include <complex>

const int MAX_N = 100;
typedef std::complex<float> Complex;

struct MatrixData {
    int rows = 0;
    int cols = 0;
    Complex data[MAX_N][MAX_N];
};
