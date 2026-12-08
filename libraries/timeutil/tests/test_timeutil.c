#include "timeutil.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    time_t start = time_now();
    time_t end = start + 5;

    assert(time_elapsed(start, end) == 5);

    char buffer[64];
    assert(time_format_now(buffer, sizeof(buffer)));

    puts("timeutil: PASS");
    return 0;
}
