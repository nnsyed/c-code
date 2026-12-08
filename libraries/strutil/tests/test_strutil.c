#include "strutil.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[] = "hello";

    assert(str_length(s) == 5);

    str_uppercase(s);
    assert(strcmp(s, "HELLO") == 0);

    str_reverse(s);
    assert(strcmp(s, "OLLEH") == 0);

    puts("strutil: PASS");
    return 0;
}
