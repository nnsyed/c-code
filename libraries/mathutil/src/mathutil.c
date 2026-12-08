#include "mathutil.h"
#include <math.h>

double math_add(double a, double b) { return a + b; }
double math_sub(double a, double b) { return a - b; }
double math_mul(double a, double b) { return a * b; }
double math_div(double a, double b)
{
    return b == 0.0 ? NAN : a / b;
}
