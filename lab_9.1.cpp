//////////////////////////////////////////////////////////////////////////////
// Lab_9_1.cpp
// головний файл проекту – функція main
// Варіант 15: sin(x)/x = sum( (-1)^n * x^(2n) / (2n+1)! )
#include <iostream>
#include <iomanip>
#include <math.h>
#include "dod.h"
#include "sum.h"
#include "var.h"

using namespace std;
using namespace nsDod;
using namespace nsSum;
using namespace nsVar;

// точне значення функції sin(x)/x (у точці 0 границя дорівнює 1)
double f(double t) {
    return (t == 0.0) ? 1.0 : sin(t) / t;
}

int main()
{
    cout << "x_p = "; cin >> x_p;
    cout << "x_k = "; cin >> x_k;
    cout << "dx  = "; cin >> dx;
    cout << "e   = "; cin >> e;
    cout << endl;

    cout << "Taylor series for sin(x)/x" << endl;
    cout << "+----------+----------------+----------------+-----+" << endl;
    cout << "|" << setw(10) << "x"
        << "|" << setw(16) << "sin(x)/x"
        << "|" << setw(16) << "S"
        << "|" << setw(5) << "n" << "|" << endl;
    cout << "+----------+----------------+----------------+-----+" << endl;

    x = x_p;
    while (x <= x_k + dx / 2) {          // допуск на похибку накопичення x += dx
        sum();                           // виклик процедури обчислення суми

        cout << "|" << setw(10) << fixed << setprecision(4) << x
            << "|" << setw(16) << setprecision(8) << f(x)
            << "|" << setw(16) << s
            << "|" << setw(5) << n << "|" << endl;

        x += dx;
    }
    cout << "+----------+----------------+----------------+-----+" << endl;

    cin.get(); cin.get();
    return 0;
}
//////////////////////////////////////////////////////////////////////////////
// var.h
// заголовний файл – оголошення глобальних змінних
#pragma once

namespace nsVar {
    extern int n;                                  // кількість доданків
    extern double x, x_p, x_k, dx, e, a, s;        // аргумент, межі, крок, точність,
    // поточний доданок, сума ряду
}
//////////////////////////////////////////////////////////////////////////////
// var.cpp
// файл реалізації – визначення глобальних змінних
#include "var.h"

namespace nsVar {
    int n;
    double x, x_p, x_k, dx, e, a, s;
}
//////////////////////////////////////////////////////////////////////////////
// dod.h
// заголовний файл – оголошення функції обчислення доданку
#pragma once

namespace nsDod {
    void dod();
}
//////////////////////////////////////////////////////////////////////////////
// dod.cpp
// файл реалізації функції обчислення наступного доданку
#include "dod.h"
#include "var.h"

using namespace nsVar;

void nsDod::dod() {
    // a(n) = a(n-1) * ( -x^2 / ((2n)(2n+1)) )
    a *= -x * x / ((2.0 * n) * (2.0 * n + 1.0));
}
//////////////////////////////////////////////////////////////////////////////
// sum.h
// заголовний файл – оголошення функції обчислення суми ряду
#pragma once

namespace nsSum {
    void sum();
}
//////////////////////////////////////////////////////////////////////////////
// sum.cpp
// файл реалізації функції обчислення суми ряду
#include <math.h>
#include "dod.h"
#include "sum.h"
#include "var.h"

using namespace nsDod;
using namespace nsVar;

void nsSum::sum() {
    n = 0;
    a = 1;              // перший доданок
    s = a;
    do {
        n++;
        dod();          // обчислення наступного доданку за рекурентним співвідношенням
        s += a;
    } while (fabs(a) > e);
}
