#include "mathutil.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char **argv)
{
    if (argc != 4) {
        printf("Usage: calc add|sub|mul|div A B\n");
        return 1;
    }

    double a = strtod(argv[2], NULL);
    double b = strtod(argv[3], NULL);
    double result;

    if (!strcmp(argv[1], "add")) result = math_add(a, b);
    else if (!strcmp(argv[1], "sub")) result = math_sub(a, b);
    else if (!strcmp(argv[1], "mul")) result = math_mul(a, b);
    else if (!strcmp(argv[1], "div")) result = math_div(a, b);
    else {
        fprintf(stderr, "Unknown operation\n");
        return 1;
    }

    if (isnan(result)) {
        fprintf(stderr, "Invalid division by zero\n");
        return 1;
    }

    printf("Result: %.6g\n", result);
    return 0;
}
