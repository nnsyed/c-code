#include "fileutil.h"
#include "timeutil.h"
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        printf("Usage: fileinfo FILE\n");
        return 1;
    }

    if (!file_exists(argv[1])) {
        fprintf(stderr, "File does not exist\n");
        return 1;
    }

    char timestamp[64];

    printf("File: %s\n", argv[1]);
    printf("Size: %ld bytes\n", file_size(argv[1]));

    if (time_format_now(timestamp, sizeof(timestamp)))
        printf("Checked: %s\n", timestamp);

    return 0;
}
