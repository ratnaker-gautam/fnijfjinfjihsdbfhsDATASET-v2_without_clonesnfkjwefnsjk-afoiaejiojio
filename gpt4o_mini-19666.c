//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }
    dict->count = 0;
    while (fgets(dict->words[dict->count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character from string
        dict->words[dict->count][strcspn(dict->words[dict->count], "\n")] = '\0';
        dict->count++;
    }
    fclose(file);
}

bool isWordInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcasecmp(dict->words[i], word) == 0) {
            return true;
        }
    }
    return false;
}

void suggestCorrections(Dictionary *dict, const char *word) {
    printf("Here are some suggestions for '%s':\n", word);
    for (int i = 0; i < dict->count; i++) {
        if (strlen(word) - 1 <= strlen(dict->words[i]) && 
            strlen(word) + 1 >= strlen(dict->words[i])) {
            // Simple suggestion: length difference of at most 1
            printf("- %s\n", dict->words[i]);
        }
    }
}

void startSpellChecker(Dictionary *dict) {
    char input[MAX_WORD_LENGTH];
    printf("Welcome to the Visionary Spell Checker!\n");
    printf("Type a word to check its spelling or type 'exit' to leave:\n");
    
    while (true) {
        printf("> ");
        scanf("%s", input);
        if (strcasecmp(input, "exit") == 0) {
            break;
        }
        
        if (isWordInDictionary(dict, input)) {
            printf("The word '%s' is spelled correctly!\n", input);
        } else {
            printf("The word '%s' is misspelled!\n", input);
            suggestCorrections(dict, input);
        }
    }
}

int main() {
    Dictionary dict;
    loadDictionary(&dict, "dictionary.txt"); // Make sure you have a dictionary.txt file
    startSpellChecker(&dict);
    return 0;
}