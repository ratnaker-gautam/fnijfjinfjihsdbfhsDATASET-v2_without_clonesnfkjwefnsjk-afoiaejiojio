//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to check if a character is a word character
int is_word_character(char c) {
    return isalnum(c) || c == '\'';
}

// Function to count words in a given line
int count_words_in_line(const char* line) {
    int count = 0;
    int in_word = 0;
    
    for (int i = 0; line[i] != '\0'; i++) {
        if (is_word_character(line[i])) {
            if (!in_word) {
                in_word = 1;
                count++;
            }
        } else {
            in_word = 0;
        }
    }
    return count;
}

// Main word counting function
void count_words_in_file(const char* filename) {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    int total_words = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        total_words += count_words_in_line(line);
    }

    fclose(file);
    printf("Total word count in file '%s': %d\n", filename, total_words);
}

// Help function for displaying usage instructions
void display_help() {
    printf("Usage: wordcount <filename>\n");
    printf("Counts the number of words in the specified text file.\n");
}

// Function to check arguments and execute the program
int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Invalid number of arguments.\n");
        display_help();
        return EXIT_FAILURE;
    }

    count_words_in_file(argv[1]);
    return EXIT_SUCCESS;
}