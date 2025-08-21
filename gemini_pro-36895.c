//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <cat language file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        int length = strlen(line);
        for (int i = 0; i < length; i++) {
            switch (line[i]) {
                case 'a':
                    printf("meow");
                    break;
                case 'e':
                    printf("mew");
                    break;
                case 'i':
                    printf("mi");
                    break;
                case 'o':
                    printf("mo");
                    break;
                case 'u':
                    printf("mu");
                    break;
                case 'y':
                    printf("my");
                    break;
                default:
                    printf("%c", line[i]);
                    break;
            }
        }
    }

    fclose(fp);

    return EXIT_SUCCESS;
}