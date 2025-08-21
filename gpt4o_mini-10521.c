//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void count_words_lines_chars(const char *filename, int *word_count, int *line_count, int *char_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *word_count = 0;
    *line_count = 0;
    *char_count = 0;
    
    while (fgets(line, sizeof(line), file) != NULL) {
        (*line_count)++;
        for (int i = 0; line[i] != '\0'; i++) {
            (*char_count)++;
            if (isspace(line[i])) {
                // Found a space, consider checking for words
                if (i > 0 && !isspace(line[i - 1])) {
                    (*word_count)++;
                }
            }
        }
        // Account for the last word in the line if it isn't followed by whitespace
        if (line[0] != '\0' && !isspace(line[0])) {
            (*word_count)++;
        }
    }

    fclose(file);
}

void display_statistics(int words, int lines, int chars) {
    printf("Word count: %d\n", words);
    printf("Line count: %d\n", lines);
    printf("Character count: %d\n", chars);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int word_count, line_count, char_count;

    count_words_lines_chars(filename, &word_count, &line_count, &char_count);
    display_statistics(word_count, line_count, char_count);

    return EXIT_SUCCESS;
}