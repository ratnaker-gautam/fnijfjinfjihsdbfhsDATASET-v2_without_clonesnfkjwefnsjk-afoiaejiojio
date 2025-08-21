//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000
#define MAX_SUGGESTIONS 5

typedef struct Dictionary {
    char words[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int size;
} Dictionary;

// Function to load dictionary from a file
int loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        return -1;
    }
    dict->size = 0;
    while (fgets(dict->words[dict->size], MAX_WORD_LENGTH, file)) {
        dict->words[dict->size][strcspn(dict->words[dict->size], "\n")] = '\0'; // Remove newline
        dict->size++;
        if (dict->size >= MAX_DICTIONARY_SIZE) {
            break;
        }
    }
    fclose(file);
    return 0;
}

// Function to check if the word exists in the dictionary
int isWordInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcasecmp(dict->words[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest corrections for a misspelled word
void suggestCorrections(Dictionary *dict, const char *word) {
    printf("Suggestions for '%s':\n", word);
    int count = 0;

    for (int i = 0; i < dict->size && count < MAX_SUGGESTIONS; i++) {
        // Check for basic one-letter differences
        if (abs((int)strlen(dict->words[i]) - (int)strlen(word)) <= 1) {
            // Simple distance check
            if (abs((int)(strlen(dict->words[i]) - strlen(word))) <= 1) {
                printf("- %s\n", dict->words[i]);
                count++;
            }
        }
    }

    if (count == 0) {
        printf("No suggestions available.\n");
    }
}

// Function to check a sentence for spelling mistakes
void checkSpelling(Dictionary *dict) {
    char input[1000];
    printf("Enter a sentence to check: ");
    fgets(input, sizeof(input), stdin);
    
    char *word = strtok(input, " ,.-\n");
    while (word != NULL) {
        if (!isWordInDictionary(dict, word)) {
            printf("Misspelled word: '%s'\n", word);
            suggestCorrections(dict, word);
        }
        word = strtok(NULL, " ,.-\n");
    }
}

int main() {
    Dictionary dict;
    if (loadDictionary(&dict, "dictionary.txt") != 0) {
        return EXIT_FAILURE;
    }

    checkSpelling(&dict);

    return 0;
}