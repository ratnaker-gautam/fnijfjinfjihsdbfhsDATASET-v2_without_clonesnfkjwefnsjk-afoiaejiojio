//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

// Function prototypes
void countWords(const char *filename);
int isWordCharacter(char c);
void printWordCount(int count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    countWords(filename);

    return EXIT_SUCCESS;
}

// Function to count words in the given file
void countWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening the file");
        return;
    }

    char buffer[MAX_BUFFER_SIZE];
    int wordCount = 0;
    int inWord = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (isWordCharacter(buffer[i])) {
                if (!inWord) {
                    inWord = 1; // We found the beginning of a word
                    wordCount++;
                }
            } else {
                inWord = 0; // We are no longer in a word
            }
        }
    }

    fclose(file);
    printWordCount(wordCount);
}

// Function to determine if a character is part of a word
int isWordCharacter(char c) {
    return isalnum(c) || c == '\'' || c == '-' || c == '_';
}

// Function to print the total word count
void printWordCount(int count) {
    printf("Total word count: %d\n", count);
}