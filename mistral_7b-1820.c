//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 100

int main(int argc, char *argv[]) {
    FILE *fp;
    int ch, words = 0, lines = 1, chars = 0;
    char buf[BUF_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if ((fp = fopen(argv[1], "r")) == NULL) {
        perror("Error opening file");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF) {
        chars++;

        if (isspace(ch)) {
            if (words > 0)
                putchar(' ');
            putchar(ch);
            words++;
        } else if (ch == '\n') {
            lines++;
            putchar(ch);
            if (!isspace(buf[words - 1]))
                putchar(' ');
            words = 0;
        } else {
            buf[words++] = ch;
            if (words >= BUF_SIZE) {
                fputs(buf, stdout);
                words = 0;
            }
        }
    }

    if (words > 0)
        fputs(buf, stdout);

    printf("\nNumber of characters: %ld\n", chars);
    printf("Number of words: %ld\n", words + lines);
    printf("Number of lines: %ld\n", lines);

    fclose(fp);
    return 0;
}