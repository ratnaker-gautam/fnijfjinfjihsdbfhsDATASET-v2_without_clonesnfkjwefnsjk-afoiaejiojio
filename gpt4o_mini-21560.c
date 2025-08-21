//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define DICT_SIZE 10

typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} DictionaryEntry;

// Function to translate from English to Alien Language
void translateToAlien(DictionaryEntry dict[], int dictSize, char *input) {
    char *token = strtok(input, " ");
    printf("Translated to Alien Language:\n");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < dictSize; i++) {
            if (strcmp(token, dict[i].english) == 0) {
                printf("%s ", dict[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token);  // If not found, print the word as is
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to add entry to the dictionary
void addDictionaryEntry(DictionaryEntry dict[], int *dictSize, char *english, char *alien) {
    if (*dictSize < DICT_SIZE) {
        strcpy(dict[*dictSize].english, english);
        strcpy(dict[*dictSize].alien, alien);
        (*dictSize)++;
    } else {
        printf("Dictionary is full! Cannot add more entries.\n");
    }
}

// Function to display the entire dictionary
void displayDictionary(DictionaryEntry dict[], int dictSize) {
    printf("\nCurrent Dictionary:\n");
    for (int i = 0; i < dictSize; i++) {
        printf("%s -> %s\n", dict[i].english, dict[i].alien);
    }
}

int main() {
    DictionaryEntry dictionary[DICT_SIZE];
    int dictSize = 0;
    
    // Adding some sample entries to the dictionary
    addDictionaryEntry(dictionary, &dictSize, "hello", "zokto");
    addDictionaryEntry(dictionary, &dictSize, "world", "bletor");
    addDictionaryEntry(dictionary, &dictSize, "good", "grum");
    addDictionaryEntry(dictionary, &dictSize, "morning", "zlieb");
    addDictionaryEntry(dictionary, &dictSize, "night", "vlar");
    addDictionaryEntry(dictionary, &dictSize, "friend", "shambra");
    addDictionaryEntry(dictionary, &dictSize, "alien", "threlx");
    addDictionaryEntry(dictionary, &dictSize, "language", "zorku");
    addDictionaryEntry(dictionary, &dictSize, "computer", "plarfu");
    addDictionaryEntry(dictionary, &dictSize, "program", "skren");

    // Display the current dictionary
    displayDictionary(dictionary, dictSize);
    
    char input[MAX_LENGTH];
    printf("\nEnter a sentence in English to translate to Alien Language:\n");
    fgets(input, sizeof(input), stdin);
    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Translate to Alien Language
    translateToAlien(dictionary, dictSize, input);

    return 0;
}