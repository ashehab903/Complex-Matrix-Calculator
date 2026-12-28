#include <iostream>
#include "parser.h"

using namespace std;

int main()
{
    string input1 = "[1 2;3 4]";

    cout << validateFormat(input1) << endl;

    Matrix m1 = parseMatrix(input1);
    m1.print();

    string input2 = "[3+2i 4-5i;6 2i]";

    cout << validateFormat(input2) << endl;

    Matrix m2 = parseMatrix(input2);
    m2.print();

    cout << validateFormat("[1 2 3;4 5]") << endl;

    cout << validateFormat("[1 ABC;3 4]") << endl;
    
    cout << validateFormat("[]") << endl;

    cout << validateFormat("[1 2;3]") << endl;

    cout << validateFormat("[1 2;3 4;5 6]") << endl;

    cout << validateFormat("[1.5 -2.7;3 4]") << endl;

    cout << validateFormat("[i -i;2i 3+4i]") << endl;

    return 0;
}