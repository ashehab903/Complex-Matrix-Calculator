#include "parser.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
using namespace std;

bool isRealNumber(string s)
{
    if (s.empty())
        return false;

    int i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    bool hasDigit = false;
    bool hasDot = false;

    for (; i < s.length(); i++)
    {
        if (s[i] >= '0' && s[i] <= '9')
            hasDigit = true;
        else if (s[i] == '.' && !hasDot)
            hasDot = true;
        else
            return false;
    }

    return hasDigit;
}

bool isValidNumber(string s)
{
    if (s.empty())
        return false;

    if (s[s.length() - 1] != 'i')
        return isRealNumber(s);

    s = s.substr(0, s.length() - 1);

    if (s.empty() || s == "+" || s == "-")
        return true;

    for (int i = 1; i < s.length(); i++)
    {
        if (s[i] == '+' || s[i] == '-')
        {
            string realPart = s.substr(0, i);
            string imagPart = s.substr(i);

            if (!isRealNumber(realPart))
                return false;

            if (imagPart == "+" || imagPart == "-")
                return true;

            if (imagPart[1] == '+' || imagPart[1] == '-')
                return false;       // e.g. 2+-3i

            return isRealNumber(imagPart.substr(1));
        }
    }

    return isRealNumber(s);
}

float convertReal(string s)
{
    return strtof(s.c_str(), nullptr);
}

void splitComplex(string s, float &re, float &im)
{
    re = 0;
    im = 0;

    if (s[s.length() - 1] != 'i')
    {
        re = convertReal(s);
        return;
    }

    s = s.substr(0, s.length() - 1);

    if (s.empty() || s == "+")
    {
        im = 1;
        return;
    }

    if (s == "-")
    {
        im = -1;
        return;
    }

    for (int i = 1; i < s.length(); i++)
    {
        if (s[i] == '+' || s[i] == '-')
        {
            re = convertReal(s.substr(0, i));
            string imagPart = s.substr(i);
            if (imagPart == "+")
                im = 1;             // e.g. 3+i
            else if (imagPart == "-")
                im = -1;            // e.g. 3-i
            else
                im = convertReal(imagPart);
            return;
        }
    }

    im = convertReal(s);
}

bool validateFormat(string input)
{
    if (input.length() < 3)
        return false;

    if (input[0] != '[' || input[input.length() - 1] != ']')
        return false;

    input = input.substr(1, input.length() - 2);

    if (input.empty())
        return false;

    if (input[input.length() - 1] == ';')   // missing last row
        return false;

    if (input.find('[') != string::npos ||
        input.find(']') != string::npos)
        return false;

    stringstream rowsStream(input);
    string row;
    int expectedCols = -1;
    int rowCount = 0;

    while (getline(rowsStream, row, ';'))
    {
        stringstream ss(row);
        string element;
        int count = 0;

        while (ss >> element)
        {
            if (!isValidNumber(element))
                return false;

            count++;
        }

        if (count == 0)
            return false;

        if (expectedCols == -1)
            expectedCols = count;
        else if (count != expectedCols)
            return false;

        rowCount++;

        if (rowCount > 100 || count > 100)
            return false;
    }

    return true;
}

Matrix parseMatrix(string input)
{
    if (!validateFormat(input))
    {
        cout << "ERROR" << endl;
        exit(0);
    }

    input = input.substr(1, input.length() - 2);

    stringstream rowsStream(input);
    string row;
    int rows = 0;
    int cols = 0;

    while (getline(rowsStream, row, ';'))
    {
        stringstream ss(row);
        string element;
        int count = 0;

        while (ss >> element)
            count++;

        if (rows == 0)
            cols = count;

        rows++;
    }

    Matrix result(rows, cols);

    stringstream dataStream(input);
    int r = 0;

    while (getline(dataStream, row, ';'))
    {
        stringstream ss(row);
        string element;
        int c = 0;

        while (ss >> element)
        {
            float realPart, imagPart;
            splitComplex(element, realPart, imagPart);
            result.setElement(r, c, realPart, imagPart);
            c++;
        }

        r++;
    }

    return result;
}