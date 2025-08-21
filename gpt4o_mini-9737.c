//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

// Struct to hold the word count information
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void countWordsInLine(char *line, WordCount *wordCounts, int *wordCountSize);
void sortWordCounts(WordCount *wordCounts, int wordCountSize);
void printWordCounts(WordCount *wordCounts, int wordCountSize);
int isWordCharacter(char c);
void toLowercase(char *str);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Failed to open the file");
        return EXIT_FAILURE;
    }

    WordCount wordCounts[MAX_LINE_LENGTH];
    int wordCountSize = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        countWordsInLine(line, wordCounts, &wordCountSize);
    }

    fclose(file);
    
    sortWordCounts(wordCounts, wordCountSize);
    printWordCounts(wordCounts, wordCountSize);
    
    return EXIT_SUCCESS;
}

// Function to count words in a line and update the word count array
void countWordsInLine(char *line, WordCount *wordCounts, int *wordCountSize) {
    char *token = strtok(line, " \n\t.,;:!?'\"()[]{}");
    
    while (token != NULL) {
        toLowercase(token);
        int found = 0;

        for (int i = 0; i < *wordCountSize; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && *wordCountSize < MAX_LINE_LENGTH) {
            strcpy(wordCounts[*wordCountSize].word, token);
            wordCounts[*wordCountSize].count = 1;
            (*wordCountSize)++;
        }

        token = strtok(NULL, " \n\t.,;:!?'\"()[]{}");
    }
}

// Function to sort the word counts in descending order
void sortWordCounts(WordCount *wordCounts, int wordCountSize) {
    for (int i = 0; i < wordCountSize - 1; i++) {
        for (int j = 0; j < wordCountSize - i - 1; j++) {
            if (wordCounts[j].count < wordCounts[j + 1].count) {
                WordCount temp = wordCounts[j];
                wordCounts[j] = wordCounts[j + 1];
                wordCounts[j + 1] = temp;
            }
        }
    }
}

// Function to print the word counts
void printWordCounts(WordCount *wordCounts, int wordCountSize) {
    printf("%-20s %s\n", "Word", "Count");
    printf("%-20s %s\n", "----", "-----");
    for (int i = 0; i < wordCountSize; i++) {
        printf("%-20s %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// Function to check if a character is part of a word
int isWordCharacter(char c) {
    return isalnum(c) || c == '_';
}

// Function to convert a string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}