//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void count_words_lines_chars(FILE *file, int *word_count, int *line_count, int *char_count) {
    char line[MAX_LINE_LENGTH];
    int in_word = 0;

    while (fgets(line, sizeof(line), file)) {
        (*line_count)++;
        (*char_count) += strlen(line);
        
        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                in_word = 0; // end of a word
            } else if (!in_word) {
                in_word = 1; // start of a new word
                (*word_count)++;
            }
        }
    }
}

void display_usage(char *program_name) {
    printf("Usage: %s <file_name>\n", program_name);
    printf("Counts the number of words, lines, and characters in the specified file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char *file_name = argv[1];
    FILE *file = fopen(file_name, "r");
    
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int word_count = 0;
    int line_count = 0;
    int char_count = 0;

    count_words_lines_chars(file, &word_count, &line_count, &char_count);

    fclose(file);

    printf("File: %s\n", file_name);
    printf("Lines: %d\n", line_count);
    printf("Words: %d\n", word_count);
    printf("Characters: %d\n", char_count);

    return EXIT_SUCCESS;
}