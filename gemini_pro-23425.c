//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFLEN 1024

int main(int argc, char **argv) {
    char buf[BUFLEN];
    char *p;
    int intag = 0;
    int inscript = 0;
    int inscripttag = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    while (fgets(buf, BUFLEN, fp)) {
        p = buf;
        while (*p) {
            if (*p == '<') {
                intag = 1;
                if (*(p + 1) == '/') {
                    inscripttag = 0;
                } else if (*(p + 1) == '!') {
                    inscripttag = 1;
                } else {
                    inscripttag = 2;
                }
            } else if (*p == '>') {
                intag = 0;
            } else if (*p == '"') {
                inscript = !inscript;
            } else if (*p == '\n') {
                *p = '\0';
            }
            if (!intag && !inscript && !inscripttag) {
                printf("    ");
            }
            printf("%c", *p++);
        }
    }

    fclose(fp);
    return EXIT_SUCCESS;
}