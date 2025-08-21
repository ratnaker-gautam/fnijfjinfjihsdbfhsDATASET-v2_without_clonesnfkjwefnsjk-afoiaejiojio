//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to count words, lines, and characters while processing the text
void process_text(const char *filename, int *word_count, int *line_count, int *char_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        (*line_count)++;
        (*char_count) += strlen(line);

        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            (*word_count)++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

// Function to reverse the contents of the text file and write it to a new file
void reverse_text(const char *input_filename, const char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fclose(input_file);
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }

    fseek(input_file, 0, SEEK_END);
    long file_size = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    char *buffer = malloc(file_size + 1);
    if (buffer == NULL) {
        fclose(input_file);
        fclose(output_file);
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    fread(buffer, 1, file_size, input_file);
    buffer[file_size] = '\0';

    for (long i = file_size - 1; i >= 0; i--) {
        fputc(buffer[i], output_file);
    }

    free(buffer);
    fclose(input_file);
    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int word_count = 0, line_count = 0, char_count = 0;

    // Process the text file
    process_text(argv[1], &word_count, &line_count, &char_count);

    // Output the statistics
    printf("Text Processing Report:\n");
    printf("Lines: %d\n", line_count);
    printf("Words: %d\n", word_count);
    printf("Characters: %d\n", char_count);

    // Reverse the text and write to the output file
    reverse_text(argv[1], argv[2]);

    printf("Reversed content has been saved to: %s\n", argv[2]);

    return EXIT_SUCCESS;
}