//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file) != NULL) {
        char *p = line;

        while (*p != '\0') {
            switch (*p) {
                case 'a':
                    *p = 'o';
                    break;
                case 'e':
                    *p = 'i';
                    break;
                case 'i':
                    *p = 'a';
                    break;
                case 'o':
                    *p = 'e';
                    break;
                case 'u':
                    *p = 'o';
                    break;
            }

            p++;
        }

        printf("%s", line);
    }

    fclose(input_file);

    return EXIT_SUCCESS;
}