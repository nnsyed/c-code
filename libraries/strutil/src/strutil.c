#include "strutil.h"
#include <ctype.h>
#include <string.h>

size_t str_length(const char *s)
{
    return s ? strlen(s) : 0;
}

void str_reverse(char *s)
{
    if (!s) return;

    size_t n = strlen(s);
    for (size_t i = 0; i < n / 2; i++) {
        char c = s[i];
        s[i] = s[n - i - 1];
        s[n - i - 1] = c;
    }
}

void str_uppercase(char *s)
{
    if (!s) return;

    while (*s) {
        *s = (char)toupper((unsigned char)*s);
        s++;
    }
}
