//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void printBanner() {
    printf("=====================================\n");
    printf("     WELCOME TO C WORD COUNT TOOL    \n");
    printf("          A Retro Style Program      \n");
    printf("=====================================\n");
}

void count_words_in_line(const char *line, int *word_count, int *char_count) {
    const char *delimiters = " \t\n\v\f\r";
    char *line_copy = strdup(line);  // Duplicate the line for tokenization
    
    char *token = strtok(line_copy, delimiters);
    while (token != NULL) {
        (*word_count)++;
        (*char_count) += strlen(token); // Count characters in the token
        token = strtok(NULL, delimiters);
    }
    
    free(line_copy);  // Free the duplicated line
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    int total_words = 0;
    int total_chars = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        int word_count = 0;
        int char_count = 0;

        count_words_in_line(line, &word_count, &char_count);
        total_words += word_count;
        total_chars += char_count;
    }
    
    fclose(file);
    
    printf("Total number of words: %d\n", total_words);
    printf("Total number of characters (excluding spaces): %d\n", total_chars);
}

int main(int argc, char *argv[]) {
    printBanner();

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    process_file(argv[1]);
    
    return 0;
}