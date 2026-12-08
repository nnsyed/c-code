#include "mathutil.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    assert(math_add(10, 5) == 15);
    assert(math_sub(10, 5) == 5);
    assert(math_mul(10, 5) == 50);
    assert(math_div(10, 5) == 2);
    assert(isnan(math_div(10, 0)));

    puts("mathutil: PASS");
    return 0;
}
