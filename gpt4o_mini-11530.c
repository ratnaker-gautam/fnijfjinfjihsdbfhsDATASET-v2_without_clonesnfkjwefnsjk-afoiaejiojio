//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS_IN_DICTIONARY 1000
#define MAX_LINE_LENGTH 1024

// Function Declarations
void loadDictionary(char dictionary[][MAX_WORD_LENGTH], int *totalWords);
int checkSpelling(const char *word, char dictionary[][MAX_WORD_LENGTH], int totalWords);
void toLowerCase(char *str);
void stripPunctuation(char *word);

// Main function
int main() {
    char dictionary[MAX_WORDS_IN_DICTIONARY][MAX_WORD_LENGTH];
    int totalWords = 0;

    loadDictionary(dictionary, &totalWords);

    char line[MAX_LINE_LENGTH];
    printf("Enter text to check spelling (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        if (strncmp(line, "exit", 4) == 0) {
            break;
        }

        char *token = strtok(line, " \n");
        while (token != NULL) {
            char word[MAX_WORD_LENGTH];
            strcpy(word, token);
            stripPunctuation(word);
            toLowerCase(word);

            if (strlen(word) > 0 && !checkSpelling(word, dictionary, totalWords)) {
                printf("Misspelled word: %s\n", word);
            }

            token = strtok(NULL, " \n");
        }
    }

    return 0;
}

// Function to load dictionary words from a file
void loadDictionary(char dictionary[][MAX_WORD_LENGTH], int *totalWords) {
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        perror("Failed to open dictionary file");
        exit(1);
    }

    while (fgets(dictionary[*totalWords], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character from each word
        dictionary[*totalWords][strcspn(dictionary[*totalWords], "\n")] = 0;
        (*totalWords)++;
        
        if (*totalWords >= MAX_WORDS_IN_DICTIONARY) {
            printf("Dictionary limit reached. Some words may be missing.\n");
            break;
        }
    }

    fclose(file);
}

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to strip punctuation from a word
void stripPunctuation(char *word) {
    char *src, *dst;
    src = dst = word;
    while (*src) {
        if (isalpha((unsigned char)*src) || *src == '\'') { 
            *dst++ = *src; 
        }
        src++;
    }
    *dst = '\0';
}

// Function to check if a word is present in the dictionary
int checkSpelling(const char *word, char dictionary[][MAX_WORD_LENGTH], int totalWords) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word is spelled correctly
        }
    }
    return 0; // Word is misspelled
}