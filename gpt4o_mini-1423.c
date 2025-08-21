//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

// Function prototype declarations
int isWordCharacter(char c);
int countWordsInLine(const char* line);
void readFileAndCountWords(const char* filename);

int main(int argc, char *argv[]) {
    // Check for proper usage
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Calculate the total words within the given file
    readFileAndCountWords(argv[1]);
    
    return 0;
}

// Function to check if a character is part of a word
int isWordCharacter(char c) {
    return isalnum(c) || c == '\'';  // Alphanumeric characters or apostrophes
}

// Function to count words in a single line
int countWordsInLine(const char* line) {
    int state = 0;  // 0 = outside a word, 1 = inside a word
    int wordCount = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isWordCharacter(line[i])) {
            if (state == 0) {
                state = 1;  // Transition from outside to inside a word
                wordCount++;
            }
        } else {
            state = 0;  // Transition back to outside a word
        }
    }

    return wordCount;  // Total words found in the line
}

// Function to read a file and count words
void readFileAndCountWords(const char* filename) {
    FILE* file = fopen(filename, "r");  // Open the file in read mode
    if (file == NULL) {
        perror("Error opening file");  // Check for file opening errors
        return;
    }

    char buffer[BUFFER_SIZE];
    int totalWords = 0;  // To accumulate total word count

    // Read each line and count words
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        totalWords += countWordsInLine(buffer);  // Add the count of each line
    }

    // Final output of word count
    printf("Total number of words in %s: %d\n", filename, totalWords);

    // Close the file
    fclose(file);
}