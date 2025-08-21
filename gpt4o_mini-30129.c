//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a given line
int countWords(char *line) {
    int count = 0;
    char *token;

    // Split the line into words based on whitespace
    token = strtok(line, " \n\t");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " \n\t");
    }
    return count;
}

// Function to process a file and return the total word count
int countWordsInFile(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    // Open the file
    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        // Count words in the current line
        totalWords += countWords(line);
    }

    // Close the file
    fclose(file);
    return totalWords;
}

// Function to display the word count
void displayWordCount(const char *filename, int wordCount) {
    printf("Surprise! The total number of words in the file \"%s\" is: %d\n", filename, wordCount);
}

// Main function
int main(int argc, char *argv[]) {
    // Ensure proper usage
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    
    // Count words in the specified file
    int wordCount = countWordsInFile(filename);

    // Display the surprise word count
    displayWordCount(filename, wordCount);

    return EXIT_SUCCESS;
}