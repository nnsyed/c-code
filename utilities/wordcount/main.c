#include "fileutil.h"
#include <ctype.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        printf("Usage: wordcount FILE\n");
        return 1;
    }

    if (!file_exists(argv[1])) {
        fprintf(stderr, "File does not exist\n");
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;

    long chars = 0, words = 0, lines = 0;
    int c, in_word = 0;

    while ((c = fgetc(f)) != EOF) {
        chars++;

        if (c == '\n') lines++;

        if (isspace((unsigned char)c)) {
            in_word = 0;
        } else if (!in_word) {
            words++;
            in_word = 1;
        }
    }

    fclose(f);

    printf("Lines: %ld\nWords: %ld\nCharacters: %ld\n",
           lines, words, chars);

    return 0;
}
