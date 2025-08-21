//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME_LEN 256

void extract_metadata(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    int lines = 0, words = 0, characters = 0;
    char c;
    int in_word = 0;

    while ((c = fgetc(file)) != EOF) {
        characters++;
        if (c == '\n') {
            lines++;
        }
        if (isspace(c)) {
            if (in_word) {
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
                words++;
            }
        }
    }

    // If the file ends without a newline
    if (characters > 0 && c != '\n') {
        lines++;
    }

    fclose(file);

    printf("Metadata for file: %s\n", filename);
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    extract_metadata(argv[1]);
    return EXIT_SUCCESS;
}