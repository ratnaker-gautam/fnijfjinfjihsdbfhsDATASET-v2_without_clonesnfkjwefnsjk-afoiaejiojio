//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Function to check if a character is a separator
int is_separator(char c) {
    return isspace(c) || ispunct(c);
}

// Function to count words in a string
int count_words(const char *text) {
    int count = 0;
    int in_word = 0; // A flag to indicate if we are in a word
    char current_char;

    while ((current_char = *text++) != '\0') {
        if (is_separator(current_char)) {
            if (in_word) {
                count++;
                in_word = 0; // End of a word
            }
        } else {
            in_word = 1; // Found a character that is not a separator
        }
    }

    // If the last character was part of a word, count it too
    if (in_word) {
        count++;
    }

    return count;
}

// Function to read a file and count words
int word_count_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return -1;
    }

    char line[256];
    int total_word_count = 0;

    while (fgets(line, sizeof(line), file)) {
        total_word_count += count_words(line);
    }

    fclose(file);
    return total_word_count;
}

// Function to prompt user for input and count words
void count_words_from_input() {
    char input[500];
    int total_word_count = 0;

    printf("Please enter text (end with EOF (Ctrl+D)): \n");

    while (fgets(input, sizeof(input), stdin)) {
        total_word_count += count_words(input);
    }

    printf("Total word count from input: %d\n", total_word_count);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("No file provided. Proceeding to standard input mode.\n");
        count_words_from_input();
        return 0;
    }

    // The program counts words in the provided file
    int total_word_count = word_count_from_file(argv[1]);
    if (total_word_count >= 0) {
        printf("Total word count in file '%s': %d\n", argv[1], total_word_count);
    }

    return 0;
}