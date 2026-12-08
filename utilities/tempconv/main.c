#include "mathutil.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc != 3) {
        printf("Usage: tempconv c2f|f2c VALUE\n");
        return 1;
    }

    double value = strtod(argv[2], NULL);
    double result;

    if (!strcmp(argv[1], "c2f"))
        result = math_add(math_mul(value, 9.0 / 5.0), 32.0);
    else if (!strcmp(argv[1], "f2c"))
        result = math_mul(math_sub(value, 32.0), 5.0 / 9.0);
    else {
        fprintf(stderr, "Unknown conversion\n");
        return 1;
    }

    printf("Result: %.2f\n", result);
    return 0;
}
