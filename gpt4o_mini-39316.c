//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
void countWords(char *filename);
void tokenizeText(char *text, int *wordCount, char words[MAX_WORDS][MAX_WORD_LENGTH]);
void displayWordCount(int wordCount, char words[MAX_WORDS][MAX_WORD_LENGTH]);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    countWords(filename);

    return 0;
}

void countWords(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char *buffer = (char *)malloc(1024 * sizeof(char));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    int wordCount = 0;
    char words[MAX_WORDS][MAX_WORD_LENGTH] = {0};
    
    while (fgets(buffer, 1024, file)) {
        tokenizeText(buffer, &wordCount, words);
    }

    fclose(file);
    free(buffer);

    displayWordCount(wordCount, words);
}

void tokenizeText(char *text, int *wordCount, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    char *token = strtok(text, " \t\n");
    while (token != NULL) {
        // Remove punctuation
        char cleanToken[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            if (isalpha(token[i])) {
                cleanToken[j++] = token[i];
            }
        }
        cleanToken[j] = '\0';

        // Add to list if not empty and not already counted
        if (strlen(cleanToken) > 0) {
            int found = 0;
            for (int i = 0; i < *wordCount; i++) {
                if (strcasecmp(words[i], cleanToken) == 0) {
                    found = 1; // Word already counted
                    break;
                }
            }
            if (!found) {
                strcpy(words[*wordCount], cleanToken);
                (*wordCount)++;
            }
        }

        token = strtok(NULL, " \t\n");
    }
}

void displayWordCount(int wordCount, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    printf("Total unique words: %d\n", wordCount);
    printf("Unique words list:\n");
    
    // Sort and display unique words
    for (int i = 0; i < wordCount; i++) {
        printf("%s\n", words[i]);
    }
}