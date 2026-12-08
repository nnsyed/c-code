#ifndef FILEUTIL_H
#define FILEUTIL_H

#include <stddef.h>

int file_exists(const char *path);
long file_size(const char *path);

#endif
