#include "timeutil.h"

time_t time_now(void)
{
    return time(NULL);
}

double time_elapsed(time_t start, time_t end)
{
    return difftime(end, start);
}

int time_format_now(char *buffer, size_t size)
{
    if (!buffer || size == 0) return 0;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    if (!t) return 0;

    return strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t) > 0;
}
