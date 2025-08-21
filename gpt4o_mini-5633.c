//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Structure to hold the dictionary of words
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

// Function to load the dictionary from a file
void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    dict->count = 0;
    while (fgets(dict->words[dict->count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character and convert to lowercase
        strtok(dict->words[dict->count], "\n");
        toLowerCase(dict->words[dict->count]);
        dict->count++;
    }
    fclose(file);
}

// Function to check if a word is in the dictionary
int isWordInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->words[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to extract words from a string
void extractWords(char *line, Dictionary *dict) {
    char *token = strtok(line, " ,.!?;:\n");
    while (token != NULL) {
        char word[MAX_WORD_LENGTH];
        strcpy(word, token);
        toLowerCase(word);
        if (!isWordInDictionary(dict, word)) {
            printf("Elementary, my dear Watson! The word '%s' is misspelled!\n", word);
        }
        token = strtok(NULL, " ,.!?;:\n");
    }
}

// Main function to execute the spell checker
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Dictionary dict;
    loadDictionary(&dict, argv[1]);

    FILE *textFile = fopen(argv[2], "r");
    if (textFile == NULL) {
        fprintf(stderr, "Could not open text file: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    char line[256];
    while (fgets(line, sizeof(line), textFile)) {
        extractWords(line, &dict);
    }

    fclose(textFile);
    printf("The investigation has concluded, and the report is ready.\n");

    return EXIT_SUCCESS;
}