#ifndef TIMEUTIL_H
#define TIMEUTIL_H

#include <stddef.h>
#include <time.h>

time_t time_now(void);
double time_elapsed(time_t start, time_t end);
int time_format_now(char *buffer, size_t size);

#endif
