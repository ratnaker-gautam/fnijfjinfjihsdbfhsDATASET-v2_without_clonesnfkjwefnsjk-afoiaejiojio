//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS_PER_LINE 200

typedef struct {
    char words[MAX_WORDS_PER_LINE][MAX_WORD_LENGTH];
    int word_count;
} LineWords;

// Function prototypes
void process_line(const char *line, LineWords *line_words);
void count_words_and_lines(const char *filename);
void display_results(int total_lines, int total_words);


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    count_words_and_lines(argv[1]);

    return EXIT_SUCCESS;
}

void count_words_and_lines(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int total_lines = 0;
    int total_words = 0;

    while (fgets(line, sizeof(line), file)) {
        total_lines++;
        LineWords line_words;
        line_words.word_count = 0;

        process_line(line, &line_words);
        total_words += line_words.word_count;
    }

    fclose(file);
    display_results(total_lines, total_words);
}

void process_line(const char *line, LineWords *line_words) {
    char *token;
    char buffer[MAX_LINE_LENGTH];

    // Make a copy of the line to avoid modifying the original
    strncpy(buffer, line, sizeof(buffer));
    buffer[sizeof(buffer) - 1] = '\0';

    // Get the first token
    token = strtok(buffer, " \n\t");
    while (token != NULL) {
        if (line_words->word_count < MAX_WORDS_PER_LINE) {
            strncpy(line_words->words[line_words->word_count], token, MAX_WORD_LENGTH - 1);
            line_words->words[line_words->word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
            line_words->word_count++;
        }
        token = strtok(NULL, " \n\t");
    }
}

void display_results(int total_lines, int total_words) {
    printf("Total lines: %d\n", total_lines);
    printf("Total words: %d\n", total_words);
}