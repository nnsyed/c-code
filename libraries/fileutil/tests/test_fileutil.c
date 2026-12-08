#include "fileutil.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    FILE *f = fopen("build/testfile.txt", "w");
    assert(f != NULL);
    fputs("hello", f);
    fclose(f);

    assert(file_exists("build/testfile.txt"));
    assert(file_size("build/testfile.txt") == 5);
    assert(!file_exists("build/missing.txt"));

    puts("fileutil: PASS");
    return 0;
}
