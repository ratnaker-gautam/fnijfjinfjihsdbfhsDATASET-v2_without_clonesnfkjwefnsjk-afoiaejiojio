//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

// Function prototypes
void countWordsInFile(const char *filename);
int isWordCharacter(char c);
void addWord(char words[][MAX_WORD_LENGTH], int *wordCount, const char *word);

int main() {
    char filename[MAX_FILENAME_LENGTH];

    printf("Welcome to the C Word Count Tool!\n");
    printf("Please enter the filename you want to analyze: ");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);
    
    // Remove newline character from the end of the filename
    filename[strcspn(filename, "\n")] = 0;
    
    countWordsInFile(filename);
    
    return 0;
}

void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    char words[1000][MAX_WORD_LENGTH];
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n");
        
        while (token != NULL) {
            if (isWordCharacter(token[0])) {
                addWord(words, &wordCount, token);
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    printf("\nTotal unique words: %d\n", wordCount);
    printf("Unique words list:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\n", words[i]);
    }
}

int isWordCharacter(char c) {
    return isalpha(c) || c == '\''; // Include apostrophes for contractions
}

void addWord(char words[][MAX_WORD_LENGTH], int *wordCount, const char *word) {
    // Check if the word is already in the list
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i], word) == 0) {
            return; // Word already exists, ignore
        }
    }
    
    // If not found, add the new word
    if (*wordCount < 1000) { // Prevent overflow
        strncpy(words[*wordCount], word, MAX_WORD_LENGTH);
        words[*wordCount][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
        (*wordCount)++;
    }
}