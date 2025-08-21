//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold word count data
typedef struct {
    int word_count;
    int line_count;
    int char_count;
} WordCountData;

// Function to initialize WordCountData structure
WordCountData init_word_count_data() {
    WordCountData data;
    data.word_count = 0;
    data.line_count = 0;
    data.char_count = 0;
    return data;
}

// Function to count words, lines, and characters in a given text
WordCountData count_words(FILE *file) {
    WordCountData data = init_word_count_data();
    char ch;
    int in_word = 0;

    while ((ch = fgetc(file)) != EOF) {
        data.char_count++; // Increment character count

        if (ch == '\n') {
            data.line_count++; // Increment line count
        }

        if (ch == ' ' || ch == '\n' || ch == '\t') {
            if (in_word) {
                data.word_count++; // Increment word count when exiting a word
                in_word = 0; // Update flag
            }
        } else {
            in_word = 1; // We're in a word
        }
    }

    // If the last character wasn't a space, newline, or tab
    if (in_word) {
        data.word_count++; // Count the last word
    }

    return data;
}

// Helper function to print the results
void print_word_count_data(WordCountData data, const char *filename) {
    printf("File: %s\n", filename);
    printf("Words: %d\n", data.word_count);
    printf("Lines: %d\n", data.line_count);
    printf("Characters: %d\n", data.char_count);
}

// Main function to read the file and count
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read and count words in the file
    WordCountData data = count_words(file);
    fclose(file); // Close the file after reading

    // Print results
    print_word_count_data(data, argv[1]);

    return EXIT_SUCCESS; // Indicate successful execution
}