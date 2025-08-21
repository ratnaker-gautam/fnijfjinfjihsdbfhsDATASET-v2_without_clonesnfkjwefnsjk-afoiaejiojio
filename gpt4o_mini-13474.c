//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS_IN_LINE 50
#define MAX_WORD_LENGTH 30

// Function declarations
void processLine(char* line);
void tokenize(char* line, char words[][MAX_WORD_LENGTH], int* wordCount);
void sortWords(char words[][MAX_WORD_LENGTH], int wordCount);
void printWords(char words[][MAX_WORD_LENGTH], int wordCount);

int main() {
    FILE *inputFile, *outputFile;
    char line[MAX_LINE_LENGTH];

    // Open input and output files
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }
    
    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return EXIT_FAILURE;
    }

    // Read lines from the input file
    while (fgets(line, sizeof(line), inputFile)) {
        processLine(line);
        fprintf(outputFile, "%s", line);
    }

    // Close the files
    fclose(inputFile);
    fclose(outputFile);

    printf("Processing complete. Check output.txt for results.\n");
    return EXIT_SUCCESS;
}

void processLine(char* line) {
    char words[MAX_WORDS_IN_LINE][MAX_WORD_LENGTH];
    int wordCount = 0;

    // Tokenize the line into words
    tokenize(line, words, &wordCount);

    // Sort the words
    sortWords(words, wordCount);

    // Prepare the line to print sorted words
    line[0] = '\0'; // Clear the line

    for (int i = 0; i < wordCount; i++) {
        strcat(line, words[i]);
        if (i < wordCount - 1) {
            strcat(line, " ");
        }
    }
}

// Tokenizes a line into words
void tokenize(char* line, char words[][MAX_WORD_LENGTH], int* wordCount) {
    char* token = strtok(line, " \n");
    *wordCount = 0;

    while (token != NULL && *wordCount < MAX_WORDS_IN_LINE) {
        strncpy(words[*wordCount], token, MAX_WORD_LENGTH - 1);
        words[*wordCount][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        (*wordCount)++;
        token = strtok(NULL, " \n");
    }
}

// Sorts the words using a simple bubble sort
void sortWords(char words[][MAX_WORD_LENGTH], int wordCount) {
    char temp[MAX_WORD_LENGTH];

    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = 0; j < wordCount - i - 1; j++) {
            if (strcmp(words[j], words[j + 1]) > 0) {
                // Swap words
                strcpy(temp, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], temp);
            }
        }
    }
}

// Prints the words (for debugging purposes)
void printWords(char words[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}