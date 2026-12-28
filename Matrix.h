#pragma once
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <iomanip>

using namespace std;

class Matrix {
private:
    int rows;
    int cols;
    float real[100][100];
    float imag[100][100];

public:
    Matrix() {
        rows = 0;
        cols = 0;
    }

    Matrix(int r, int c) {
        if (r <= 0 || c <= 0 || r > 100 || c > 100) {
            cout << "ERROR" << endl;
            exit(0);
        }
        rows = r;
        cols = c;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                real[i][j] = 0;
                imag[i][j] = 0;
            }
        }
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    float getReal(int r, int c) const {
        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            cout << "ERROR" << endl;
            exit(0);
        }
        return real[r][c];
    }

    float getImag(int r, int c) const {
        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            cout << "ERROR" << endl;
            exit(0);
        }
        return imag[r][c];
    }

    void setElement(int r, int c, float re, float im) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            cout << "ERROR" << endl;
            exit(0);
        }
        real[r][c] = re;
        imag[r][c] = im;
    }

    void print() const {
        cout << setprecision(7);
        cout << "[";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                float re = round(real[i][j] * 10000) / 10000;
                float im = round(imag[i][j] * 10000) / 10000;

                if (re == 0) re = 0;
                if (im == 0) im = 0;

                if (im == 0) {
                    cout << re;
                }
                else if (re == 0) {
                    if (im == 1) cout << "i";
                    else if (im == -1) cout << "-i";
                    else cout << im << "i";
                }
                else {
                    cout << re;
                    if (im == 1) cout << "+i";
                    else if (im == -1) cout << "-i";
                    else if (im > 0) cout << "+" << im << "i";
                    else cout << im << "i";
                }

                if (j < cols - 1) cout << " ";
            }
            if (i < rows - 1) cout << ";";
        }
        cout << "]" << endl;
    }
};