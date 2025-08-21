//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define DICTIONARY_SIZE 10

typedef struct {
    char english[MAX_INPUT_LENGTH];
    char alien[MAX_INPUT_LENGTH];
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE];

// Function to initialize the dictionary with English and corresponding alien language
void initializeDictionary() {
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "zog");
    strcpy(dictionary[1].english, "world");
    strcpy(dictionary[1].alien, "blip");
    strcpy(dictionary[2].english, "my");
    strcpy(dictionary[2].alien, "frib");
    strcpy(dictionary[3].english, "name");
    strcpy(dictionary[3].alien, "nork");
    strcpy(dictionary[4].english, "is");
    strcpy(dictionary[4].alien, "kree");
    strcpy(dictionary[5].english, "goodbye");
    strcpy(dictionary[5].alien, "florp");
    strcpy(dictionary[6].english, "friend");
    strcpy(dictionary[6].alien, "quoo");
    strcpy(dictionary[7].english, "yes");
    strcpy(dictionary[7].alien, "yip");
    strcpy(dictionary[8].english, "no");
    strcpy(dictionary[8].alien, "naw");
    strcpy(dictionary[9].english, "thanks");
    strcpy(dictionary[9].alien, "gribo");
}

// Function to translate a single English word to the alien language
char* translateToAlien(char* word) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(dictionary[i].english, word) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // Return NULL if the word is not found
}

// Function to translate a full sentence
void translateSentence(char* sentence) {
    char* token = strtok(sentence, " ");
    while (token != NULL) {
        char* translation = translateToAlien(token);
        if (translation != NULL) {
            printf("%s ", translation);
        } else {
            printf("%s ", token); // Print the original word if not found
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];

    // Initialize the alien dictionary
    initializeDictionary();

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }
        
        // Translate the input sentence to alien language
        translateSentence(input);
    }

    return 0;
}