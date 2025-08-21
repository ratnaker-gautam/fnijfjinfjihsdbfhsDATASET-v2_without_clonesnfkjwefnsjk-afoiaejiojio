//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024

// Function Prototypes
void to_uppercase(char *str);
void count_words_and_lines(char *filename);
char *get_file_extension(const char *filename);
void process_text(char *input_filename, char *output_filename);
void display_error(const char *message);

int main(int argc, char *argv[]) {
    if (argc < 3) {
        display_error("Usage: text_processor <input_file> <output_file>");
        return EXIT_FAILURE;
    }

    char *input_file = argv[1];
    char *output_file = argv[2];

    // Count words and lines in the input file
    count_words_and_lines(input_file);
    
    // Process the text: convert to uppercase and save to output file
    process_text(input_file, output_file);
    
    printf("Text processing complete. Output saved to '%s'.\n", output_file);

    return EXIT_SUCCESS;
}

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to count words and lines in a file
void count_words_and_lines(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        display_error("Could not open input file for counting.");
        return;
    }

    int lines = 0, words = 0;
    char c;
    int in_word = 0;

    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') {
            lines++;
        }
        if (isspace(c)) {
            if (in_word) {
                words++;
                in_word = 0;
            }
        } else {
            in_word = 1;
        }
    }

    if (in_word) {
        words++;
    }
    lines++; // Count the last line if not empty

    fclose(file);
    printf("Statistics for '%s':\n", filename);
    printf("Lines: %d, Words: %d\n", lines, words);
}

// Function to get the file extension
char *get_file_extension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (!dot || dot == filename) return "";
    return (char *)(dot + 1);
}

// Function to process the text and save to a new file
void process_text(char *input_filename, char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        display_error("Error opening input file for processing.");
        return;
    }

    FILE *output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fclose(input_file);
        display_error("Error opening output file for writing.");
        return;
    }

    char line[MAX_SIZE];
    while (fgets(line, sizeof(line), input_file)) {
        to_uppercase(line);
        fputs(line, output_file);
    }

    fclose(input_file);
    fclose(output_file);
}

// Function to display an error message
void display_error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
}