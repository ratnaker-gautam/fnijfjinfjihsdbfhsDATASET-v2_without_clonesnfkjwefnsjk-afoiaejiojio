//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void countWordsAndChars(const char *filename, int *lines, int *words, int *chars) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lines)++;
        char *ptr = line;
        int inWord = 0;

        for (int i = 0; line[i] != '\0'; i++) {
            (*chars)++;
            if (isspace(line[i])) {
                inWord = 0; // End of a word
            } else {
                if (inWord == 0) {
                    inWord = 1; // Start of a new word
                    (*words)++;
                }
            }
        }
    }

    if (fclose(file) != 0) {
        perror("Error closing file");
        exit(EXIT_FAILURE);
    }
}

void displayCount(int lines, int words, int chars) {
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", chars);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    int lines = 0, words = 0, chars = 0;

    countWordsAndChars(filename, &lines, &words, &chars);
    displayCount(lines, words, chars);

    return EXIT_SUCCESS;
}