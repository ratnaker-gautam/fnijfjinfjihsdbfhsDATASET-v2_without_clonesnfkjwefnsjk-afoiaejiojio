//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME 256
#define BUFFER_SIZE 1024

// Function to count words in a string
int countWords(const char* str) {
    int state = 0; // 0: outside of a word, 1: inside a word
    int wordCount = 0;

    while (*str) {
        if (isspace(*str)) {
            state = 0; // end of a word
        } else if (state == 0) {
            state = 1; // start of a new word
            wordCount++;
        }
        str++;
    }
    return wordCount;
}

// Function to read file and count total words
int countWordsInFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    int totalWords = 0;

    // Read through the file line by line
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        totalWords += countWords(buffer);
    }

    // Clean up
    fclose(file);
    return totalWords;
}

// Function to handle command-line arguments
void handleInput(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Example to enhance user experience
    for (int i = 1; i < argc; i++) {
        printf("Processing file: %s\n", argv[i]);
        int wordCount = countWordsInFile(argv[i]);
        if (wordCount != -1) { // If successful
            printf("Total words in %s: %d\n", argv[i], wordCount);
        }
    }
}

// Main function to execute the word count tool
int main(int argc, char* argv[]) {
    handleInput(argc, argv);
    return EXIT_SUCCESS;
}