//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Function to count words in a sentence
int count_words(const char *line) {
    int count = 0;
    int in_word = 0;
    
    for (int i = 0; line[i]; i++) {
        if (isspace((unsigned char)line[i])) {
            in_word = 0;
        } else {
            if (in_word == 0) {
                count++;
                in_word = 1;
            }
        }
    }
    return count;
}

// Main function to process the text
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int total_lines = 0, total_words = 0, total_chars = 0;
    
    while (fgets(line, sizeof(line), input_file)) {
        total_lines++;
        total_chars += strlen(line);
        total_words += count_words(line);

        // Convert line to uppercase
        to_uppercase(line);
        
        // Write to output file
        fprintf(output_file, "%s", line);
    }

    fclose(input_file);
    fclose(output_file);

    // Display a summary of the text processing results
    printf("Text processing complete.\n");
    printf("Total lines: %d\n", total_lines);
    printf("Total words: %d\n", total_words);
    printf("Total characters: %d\n", total_chars);
    printf("Processed content saved to %s\n", argv[2]);

    return EXIT_SUCCESS;
}