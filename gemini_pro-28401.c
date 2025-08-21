//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    int words = 0;
    int lines = 0;
    int chars = 0;
    int in_word = 0;

    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n') {
            ++lines;
        } else if (c == ' ' || c == '\t') {
            if (in_word) {
                ++words;
                in_word = 0;
            }
        } else {
            if (!in_word) {
                ++words;
                in_word = 1;
            }
            ++chars;
        }
    }

    if (in_word) {
        ++words;
    }

    printf("Words: %d\n", words);
    printf("Lines: %d\n", lines);
    printf("Characters: %d\n", chars);

    fclose(fp);
    return 0;
}