#include <iostream>
#include <sstream>
#include <string>
#include "parser.h"
#include "student3_ops.h"
#include "student4_mul_power.h"
#include "determinant_inverse.h"
#include "Division.h"
using namespace std;

static void fail() {
    cout << "ERROR" << endl;
    exit(0);
}

// reads one line and removes spaces / '\r' around it
static string readLine() {
    string s;
    if (!getline(cin, s)) fail();
    size_t start = s.find_first_not_of(" \t\r");
    if (start == string::npos) fail();
    size_t end = s.find_last_not_of(" \t\r");
    return s.substr(start, end - start + 1);
}

static int readPower() {
    string s = readLine();
    if (s.length() > 9 || s.find_first_not_of("0123456789") != string::npos) fail();
    int x = atoi(s.c_str());
    if (x < 1) fail();
    return x;
}

// print a single value in the same format as the matrix elements, without [ ]
static void printValue(complex<float> v) {
    Matrix one(1, 1);
    one.setElement(0, 0, v.real(), v.imag());
    ostringstream buffer;
    streambuf* old = cout.rdbuf(buffer.rdbuf());
    one.print();
    cout.rdbuf(old);
    string s = buffer.str();
    cout << s.substr(1, s.find(']') - 1) << endl;
}

int main() {
    static MatrixData a, b, result;

    Matrix A = parseMatrix(readLine());
    string op = readLine();

    if (op == "+" || op == "-" || op == "*") {
        toData(A, a);
        toData(parseMatrix(readLine()), b);
        bool ok = op == "+" ? addMatrix(a, b, result)
                : op == "-" ? subtractMatrix(a, b, result)
                            : multiplyMatrix(a, b, result);
        if (!ok) fail();
        toMatrix(result).print();
    }
    else if (op == "/") {
        Matrix B = parseMatrix(readLine());
        divideMatrices(A, B).print();
    }
    else if (op == "^") {
        toData(A, a);
        if (!powerMatrix(a, readPower(), result)) fail();
        toMatrix(result).print();
    }
    else if (op == "T") {
        toData(A, a);
        if (!transposeMatrix(a, result)) fail();
        toMatrix(result).print();
    }
    else if (op == "D") printValue(determinant(A));
    else if (op == "I") inverse(A).print();
    else fail();

    return 0;
}
