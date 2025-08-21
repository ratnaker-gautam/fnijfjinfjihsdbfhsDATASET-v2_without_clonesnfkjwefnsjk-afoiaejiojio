//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DICTIONARY_SIZE 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

void loadDictionary(Dictionary *dict, const char *filename);
int isWordInDictionary(Dictionary *dict, const char *word);
void checkSpelling(Dictionary *dict);
void toLowerCase(char *str);
void printSuggestions(const char *word);

int main() {
    Dictionary myDictionary;
    myDictionary.count = 0;

    loadDictionary(&myDictionary, "words.txt");

    printf("Welcome to the Spell Checker!\n");
    checkSpelling(&myDictionary);

    return 0;
}

void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%s", dict->words[dict->count]) != EOF) {
        toLowerCase(dict->words[dict->count]);
        dict->count++;
        if (dict->count >= DICTIONARY_SIZE) {
            fprintf(stderr, "Dictionary is full!\n");
            break;
        }
    }

    fclose(file);
    printf("Loaded %d words into the dictionary.\n", dict->count);
}

int isWordInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->words[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void checkSpelling(Dictionary *dict) {
    char input[MAX_WORD_LENGTH];
    
    printf("Enter words to check (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        scanf("%s", input);
        toLowerCase(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (isWordInDictionary(dict, input)) {
            printf("\"%s\" is correct.\n", input);
        } else {
            printf("\"%s\" is incorrect. Suggestions:\n", input);
            printSuggestions(input);
        }
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void printSuggestions(const char *word) {
    printf("1. %s\n", word); // Suggesting failed word as a suggestion (simple placeholder)
    // More complex suggestion logic can be implemented here if needed.
}