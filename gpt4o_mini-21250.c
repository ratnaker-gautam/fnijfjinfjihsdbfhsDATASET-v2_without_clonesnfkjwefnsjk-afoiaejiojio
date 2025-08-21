//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

// Function prototypes
void processFile(const char *filename);
void displayResults(WordFreq words[], int count, int totalLines, int totalWords, int totalChars);
int isWordChar(char c);

int main(int argc, char *argv[]) {
    // Check for filename argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Process the specified file
    processFile(argv[1]);
    return EXIT_SUCCESS;
}

// Function to process the file
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    WordFreq words[MAX_WORDS];
    int wordCount = 0;
    int totalLines = 0, totalWords = 0, totalChars = 0;
    char buffer[256];

    // Initialize words array
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
    }

    // Read the file line by line
    while (fgets(buffer, sizeof(buffer), file)) {
        totalLines++;
        totalChars += strlen(buffer);

        char *token = strtok(buffer, " \n\t\r");
        while (token != NULL) {
            // Normalize the word by converting to lower case
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }

            if (strlen(token) > 0) {
                int found = 0;
                // Count the frequency of the word
                for (int i = 0; i < wordCount; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].frequency++;
                        found = 1;
                        break;
                    }
                }

                // If the word is not found, add it
                if (!found && wordCount < MAX_WORDS) {
                    strcpy(words[wordCount].word, token);
                    words[wordCount].frequency = 1;
                    wordCount++;
                }

                totalWords++; // Increment total words count
            }

            token = strtok(NULL, " \n\t\r");
        }
    }

    fclose(file);
    
    // Display the results
    displayResults(words, wordCount, totalLines, totalWords, totalChars);
}

// Function to display the results
void displayResults(WordFreq words[], int count, int totalLines, int totalWords, int totalChars) {
    printf("Total Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
    printf("Total Characters: %d\n", totalChars);
    printf("\nWord Frequencies:\n");

    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}