//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
void processFile(const char *filename);
int isWordChar(char c);
void trimWhitespace(char *str);
void addWord(char *word, char words[][MAX_WORD_LENGTH], int *wordCount);
void printWordCounts(char words[][MAX_WORD_LENGTH], int wordCount);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    return 0;
}

// Function to read a file and count the words
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file %s.\n", filename);
        return;
    }

    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;
    char line[256];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            trimWhitespace(token);
            if (strlen(token) > 0) {
                addWord(token, words, &wordCount);
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    printWordCounts(words, wordCount);
}

// Function to determine if a character is part of a word
int isWordChar(char c) {
    return isalnum(c) || c == '\''; // Include letters, digits, and apostrophes
}

// Function to trim whitespace from the beginning and end of a string
void trimWhitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char)*str)) str++;
    // All spaces?
    if (*str == 0) return;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0'; // Null terminate string
}

// Function to add a word to the list
void addWord(char *word, char words[][MAX_WORD_LENGTH], int *wordCount) {
    // Check if the word is already in the list
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i], word) == 0) {
            return; // Word already exists
        }
    }

    // If not found, add it to the list if there's space
    if (*wordCount < MAX_WORDS) {
        strcpy(words[*wordCount], word);
        (*wordCount)++;
    } else {
        printf("Warning: Maximum word limit reached. Some words may not be counted.\n");
    }
}

// Function to print the word counts
void printWordCounts(char words[][MAX_WORD_LENGTH], int wordCount) {
    printf("Total unique words: %d\n", wordCount);
    if (wordCount == 0) {
        return;
    }
    
    // Calculate and display frequencies
    int frequencies[MAX_WORDS] = {0};
    for (int i = 0; i < wordCount; i++) {
        frequencies[i] = 0; // Reset frequency count
    }

    // Reset to process the same lines again to count frequencies
    FILE *file = fopen("sample.txt", "r"); // Assumes a new read; ideally re-use file pointer
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            trimWhitespace(token);
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i], token) == 0) {
                    frequencies[i]++;
                }
            }
            token = strtok(NULL, " \n");
        }
    }
    fclose(file);

    // Print the words with their counts
    printf("\nWord counts:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i], frequencies[i]);
    }
}