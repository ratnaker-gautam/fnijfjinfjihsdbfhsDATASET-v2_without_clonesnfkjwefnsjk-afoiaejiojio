//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000
#define LINE_LENGTH 512

// Structure to represent the Dictionary
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

// Function to initialize the dictionary
void initializeDictionary(Dictionary *dict) {
    dict->count = 0;
}

// Function to add a word to the dictionary
void addWordToDictionary(Dictionary *dict, const char *word) {
    if (dict->count < DICTIONARY_SIZE) {
        strncpy(dict->words[dict->count], word, MAX_WORD_LENGTH);
        dict->words[dict->count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        dict->count++;
    }
}

// Function to search a word in the dictionary
int searchInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcasecmp(dict->words[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to strip punctuations from a word
void stripPunctuation(char *word) {
    int len = strlen(word);
    while (len > 0 && ispunct(word[len - 1])) {
        word[len - 1] = '\0';
        len--;
    }
}

// Function to conduct spell checking
void spellCheckText(Dictionary *dict) {
    char line[LINE_LENGTH];
    printf("O, speak thy lines, and let thy words be tested:\n");
    printf("Type thy prose, and when thou art finished, thou mayest enter \"END\".\n");

    while (1) {
        printf("> ");
        fgets(line, LINE_LENGTH, stdin);
        if (strncmp(line, "END", 3) == 0) break; // Exit command

        char *word = strtok(line, " \n");
        while (word) {
            stripPunctuation(word);
            if (word[0] != '\0' && !searchInDictionary(dict, word)) {
                printf("Alas! The word '%s' dost not exist in our lexicon.\n", word);
            }
            word = strtok(NULL, " \n");
        }
    }
}

// Function to load the dictionary from a file
void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Methinks, the dictionary file is not found!\n");
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        addWordToDictionary(dict, word);
    }
    fclose(file);
}

// Main function
int main() {
    Dictionary dict;
    initializeDictionary(&dict);
    loadDictionary(&dict, "dictionary.txt"); // Expecting a dictionary text file with one word per line

    spellCheckText(&dict);

    printf("Farewell! May thy words find the light of wisdom.\n");
    return 0;
}