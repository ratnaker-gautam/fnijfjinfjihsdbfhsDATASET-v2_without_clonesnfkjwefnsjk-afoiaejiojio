//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
int countWords(const char *line);
void printUsage();

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    // Check for correct usage
    if (argc != 2) {
        printUsage();
        return EXIT_FAILURE;
    }

    // Try to open the file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        totalWords += countWords(line);
    }

    // Close the file
    fclose(file);

    // Print the total word count
    printf("Total words: %d\n", totalWords);
    return EXIT_SUCCESS;
}

// Function to count words in a line
int countWords(const char *line) {
    int wordCount = 0;
    int inWord = 0; // Flag to indicate if we are in a word

    for (int i = 0; line[i] != '\0'; i++) {
        if ((line[i] >= 'a' && line[i] <= 'z') ||
            (line[i] >= 'A' && line[i] <= 'Z')) {
            if (!inWord) {
                inWord = 1; // Start of a new word
                wordCount++;
            }
        } else {
            inWord = 0; // End of a word
        }
    }
    return wordCount;
}

// Print usage instructions
void printUsage() {
    printf("Usage: wordcount <filename>\n");
    printf("Count the number of words in the specified file.\n");
}