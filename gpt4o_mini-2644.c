//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Struct to hold a simple dictionary of words
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

// Function prototypes
void loadDictionary(Dictionary *dict, const char *filename);
int isInDictionary(const Dictionary *dict, const char *word);
void toLowerCase(char *str);
void spellCheck(const Dictionary *dict, const char *text);

int main() {
    Dictionary dict;
    char text[1000];

    // Load the dictionary from a text file
    loadDictionary(&dict, "dictionary.txt");

    // Prompt user for text input
    printf("Enter the sentence to spell check:\n");
    fgets(text, sizeof(text), stdin);

    // Perform spell check
    spellCheck(&dict, text);

    return 0;
}

// Load words into the dictionary from a file
void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    dict->count = 0;
    while (fscanf(file, "%s", dict->words[dict->count]) != EOF && dict->count < DICTIONARY_SIZE) {
        toLowerCase(dict->words[dict->count]); // Normalize to lowercase
        dict->count++;
    }
    fclose(file);
}

// Check if a word is in the dictionary
int isInDictionary(const Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->words[i], word) == 0) {
            return 1; // Found
        }
    }
    return 0; // Not found
}

// Convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Perform spell checking on the input text
void spellCheck(const Dictionary *dict, const char *text) {
    char word[MAX_WORD_LENGTH];
    int index = 0;
    int len = strlen(text);
    printf("Misspelled words:\n");

    for (int i = 0; i <= len; i++) {
        if (isalnum(text[i])) {
            word[index++] = text[i];
        } else {
            if (index > 0) {
                word[index] = '\0'; // Null-terminate the word
                toLowerCase(word); // Normalize word to lowercase
                if (!isInDictionary(dict, word)) {
                    printf("%s\n", word);
                }
                index = 0; // Reset index for the next word
            }
        }
    }
}