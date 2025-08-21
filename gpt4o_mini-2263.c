//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsAndLines(const char *filename, int *word_count, int *line_count, int *char_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char ch;
    int in_word = 0;

    *word_count = 0;
    *line_count = 0;
    *char_count = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*char_count)++;
        
        if (ch == '\n') {
            (*line_count)++;
        }
        
        if (isspace(ch)) {
            if (in_word) {
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
                (*word_count)++;
            }
        }
    }
    
    // If the file does not end with a newline, count the last line
    if (*char_count > 0 && ch != '\n') {
        (*line_count)++;
    }

    fclose(file);
}

void printCounts(const char *filename, int word_count, int line_count, int char_count) {
    printf("File: %s\n", filename);
    printf("Words: %d\n", word_count);
    printf("Lines: %d\n", line_count);
    printf("Characters: %d\n", char_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int word_count, line_count, char_count;

    countWordsAndLines(filename, &word_count, &line_count, &char_count);
    printCounts(filename, word_count, line_count, char_count);

    return EXIT_SUCCESS;
}