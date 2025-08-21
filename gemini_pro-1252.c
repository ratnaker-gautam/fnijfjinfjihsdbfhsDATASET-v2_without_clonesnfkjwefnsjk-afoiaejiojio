//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    int words = 0;
    int lines = 0;
    int chars = 0;
    int alpha = 0;
    int punct = 0;
    int digit = 0;
    int space = 0;
    int other = 0;

    if (argc == 1) {
        printf("No files specified.\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            printf("Error opening file %s.\n", argv[i]);
            return 1;
        }

        int c;
        while ((c = fgetc(fp)) != EOF) {
            chars++;

            if (isalpha(c)) {
                alpha++;
            } else if (ispunct(c)) {
                punct++;
            } else if (isdigit(c)) {
                digit++;
            } else if (isspace(c)) {
                space++;
                if (c == '\n') {
                    lines++;
                }
            } else {
                other++;
            }

            if (c == ' ' || c == '\n') {
                words++;
            }
        }

        fclose(fp);
    }

    printf("Words: %d\n", words);
    printf("Lines: %d\n", lines);
    printf("Chars: %d\n", chars);
    printf("Alpha: %d\n", alpha);
    printf("Punct: %d\n", punct);
    printf("Digit: %d\n", digit);
    printf("Space: %d\n", space);
    printf("Other: %d\n", other);

    return 0;
}