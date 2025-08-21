//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a line
int count_words(const char *line) {
    int in_word = 0;  // Flag to check if we're inside a word
    int word_count = 0;
    const char *ptr = line;

    while (*ptr) {
        if (isspace(*ptr)) {
            in_word = 0;  // We are outside a word
        } else if (!in_word) {
            in_word = 1;  // We found the start of a new word
            word_count++;  // Increment the word count
        }
        ptr++;
    }
    return word_count;
}

// Function to count characters in a line
int count_characters(const char *line) {
    return strlen(line);
}

// Function to read a file and count words and characters
void count_file(const char *filename, int *total_words, int *total_characters) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    *total_words = 0;
    *total_characters = 0;
    
    while (fgets(line, sizeof(line), file)) {
        *total_characters += count_characters(line);
        *total_words += count_words(line);
    }

    fclose(file);
}

// Function to print usage
void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    int total_words = 0;
    int total_characters = 0;
    
    count_file(argv[1], &total_words, &total_characters);
    
    printf("Total words: %d\n", total_words);
    printf("Total characters: %d\n", total_characters);

    return EXIT_SUCCESS;
}