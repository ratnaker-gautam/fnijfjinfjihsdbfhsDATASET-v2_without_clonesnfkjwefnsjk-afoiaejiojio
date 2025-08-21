//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME_LEN 100

void countWordsLinesChars(FILE *file, int *word_count, int *line_count, int *char_count) {
    int ch;
    int in_word = 0;

    *word_count = *line_count = *char_count = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*char_count)++;
        
        if (ch == '\n') {
            (*line_count)++;
        }

        if (isspace(ch)) {
            if (in_word) {
                in_word = 0;
                (*word_count)++;
            }
        } else {
            in_word = 1;
        }
    }

    if (in_word) {
        (*word_count)++;
    }
}

void displayCounts(const char *filename, int words, int lines, int chars) {
    printf("File: %s\n", filename);
    printf("Words: %d\n", words);
    printf("Lines: %d\n", lines);
    printf("Characters: %d\n", chars);
}

int main() {
    char filename[MAX_FILENAME_LEN];
    FILE *file;
    int word_count, line_count, char_count;

    printf("Welcome to the C Word Count Tool!\n");
    printf("Please enter the filename (with extension): ");
    fgets(filename, MAX_FILENAME_LEN, stdin);
    
    // Remove the newline at the end of the input
    filename[strcspn(filename, "\n")] = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    countWordsLinesChars(file, &word_count, &line_count, &char_count);
    fclose(file);

    displayCounts(filename, word_count, line_count, char_count);

    return EXIT_SUCCESS;
}