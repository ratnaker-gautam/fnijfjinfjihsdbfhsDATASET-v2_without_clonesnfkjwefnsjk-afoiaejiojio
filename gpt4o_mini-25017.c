//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
int count_words(const char *filename);
int is_delimiter(char c);

int main(int argc, char *argv[]) {
    // Step 1: Check for command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Step 2: Retrieve filename from arguments
    const char *filename = argv[1];

    // Step 3: Count words in the file
    int word_count = count_words(filename);

    // Step 4: Output the result
    if (word_count >= 0) {
        printf("Total words in '%s': %d\n", filename, word_count);
    } else {
        fprintf(stderr, "Error reading file '%s'\n", filename);
    }

    return EXIT_SUCCESS;
}

// Function to count the number of words in a file
int count_words(const char *filename) {
    // Step 1: Open the file
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1; // Error opening file
    }

    // Step 2: Initialize variables for counting
    char ch;
    int in_word = 0;
    int word_count = 0;

    // Step 3: Read the file character by character
    while ((ch = fgetc(file)) != EOF) {
        // Step 4: Check if the character is a delimiter
        if (is_delimiter(ch)) {
            // If we are currently in a word, we found the end of it
            if (in_word) {
                in_word = 0; // Mark the end of a word
                word_count++; // Increment word count
            }
        } else {
            // Character is part of a word
            in_word = 1; // Mark begin of a word
        }
    }

    // Step 5: If the file ends while we are in a word, count it
    if (in_word) {
        word_count++; // Count the last word if there's no delimiter after it
    }

    // Step 6: Close the file and return the word count
    fclose(file);
    return word_count;
}

// Function to determine if a character is a word delimiter
int is_delimiter(char c) {
    // Step 1: Check for whitespace characters
    if (c == ' ' || c == '\n' || c == '\t' || c == ',' || c == '.' || c == ';' || 
        c == '?' || c == '!' || c == '"' || c == '\'' || c == '(' || c == ')') {
        return 1; // It is a delimiter
    }

    // Step 2: Otherwise, it's not a delimiter
    return 0; // It is not a delimiter
}