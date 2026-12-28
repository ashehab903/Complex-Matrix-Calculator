#include <iostream>
#include <string>
#include "parser.h"
#include "Division.h"
using namespace std;

int main() {
    string first, second;
    getline(cin, first);    // matrix A
    getline(cin, second);   // matrix B

    Matrix A = parseMatrix(first);
    Matrix B = parseMatrix(second);

    divideMatrices(A, B).print();   // A / B
    return 0;
}
