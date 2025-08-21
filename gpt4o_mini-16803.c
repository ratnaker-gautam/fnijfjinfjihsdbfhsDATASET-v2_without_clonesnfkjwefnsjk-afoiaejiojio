//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Function to check whether a character is a word delimiter
int is_delimiter(char ch) {
    return isspace(ch) || ispunct(ch);
}

// Function to count words in a line
int count_words(const char *line) {
    int count = 0;
    int in_word = 0;

    for (const char *p = line; *p; p++) {
        if (is_delimiter(*p)) {
            if (in_word) {
                count++;
                in_word = 0;
            }
        } else {
            in_word = 1;
        }
    }

    // Check if the line ended while in a word
    if (in_word) {
        count++;
    }
    
    return count;
}

// Function to count letters in a line
int count_letters(const char *line) {
    int count = 0;
    for (const char *p = line; *p; p++) {
        if (isalpha(*p)) {
            count++;
        }
    }
    return count;
}

// Function to count sentences in a line
int count_sentences(const char *line) {
    int count = 0;
    for (const char *p = line; *p; p++) {
        if (*p == '.' || *p == '!' || *p == '?') {
            count++;
        }
    }
    return count;
}

// Main function that drives the word count tool
int main(int argc, char *argv[]) {
    // Check if filename is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0, total_letters = 0, total_sentences = 0;

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
        total_letters += count_letters(line);
        total_sentences += count_sentences(line);
    }

    // Close the file
    fclose(file);

    // Output the results
    printf("Total words: %d\n", total_words);
    printf("Total letters: %d\n", total_letters);
    printf("Total sentences: %d\n", total_sentences);

    return EXIT_SUCCESS;
}