//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void count_text_statistics(const char *filename, int *line_count, int *word_count, int *char_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *line_count = 0;
    *word_count = 0;
    *char_count = 0;

    while (fgets(line, sizeof(line), file)) {
        (*line_count)++;  // Increment line count
        
        char *token = strtok(line, " \t\n");  // Tokenizing line by space, tab, and newline
        
        while (token) {
            (*word_count)++;  // Increment word count
            (*char_count) += strlen(token);  // Increment character count with the length of token
            token = strtok(NULL, " \t\n");  // Continue tokenizing
        }
        
        // Count characters including spaces and newlines
        *char_count += strlen(line);
    }

    fclose(file);
}

void write_statistics_to_file(const char *filename, int line_count, int word_count, int char_count) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "Line Count: %d\n", line_count);
    fprintf(file, "Word Count: %d\n", word_count);
    fprintf(file, "Character Count: %d\n", char_count);

    fclose(file);
}

void print_usage() {
    printf("Usage: text_processor <input_file> <output_file>\n");
    printf("This program reads the specified input text file and counts the number of lines, words, and characters.\n");
    printf("The statistics are then written to the specified output file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    int line_count = 0;
    int word_count = 0;
    int char_count = 0;

    count_text_statistics(input_file, &line_count, &word_count, &char_count);
    write_statistics_to_file(output_file, line_count, word_count, char_count);

    printf("Finished processing the file '%s'.\n", input_file);
    printf("Statistics written to '%s'.\n", output_file);
    printf("Lines: %d, Words: %d, Characters: %d\n", line_count, word_count, char_count);

    return EXIT_SUCCESS;
}