#include "fileutil.h"
#include <sys/stat.h>

int file_exists(const char *path)
{
    struct stat st;
    return path && stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

long file_size(const char *path)
{
    struct stat st;

    if (!path || stat(path, &st) != 0)
        return -1;

    return (long)st.st_size;
}
