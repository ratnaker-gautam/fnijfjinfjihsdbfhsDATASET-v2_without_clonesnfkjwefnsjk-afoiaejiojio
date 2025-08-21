//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 1024
#define MAX_WORD_LEN 20
#define DICTIONARY_SIZE 10

// Structure to hold the word translation
typedef struct {
    char english[MAX_WORD_LEN];
    char cat[MAX_WORD_LEN];
} TranslationPair;

// Function to translate a single word
char* translateWord(char* word, TranslationPair dictionary[]) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].cat;
        }
    }
    return word; // return original word if no translation found
}

// Main function
int main() {
    // Define the translation dictionary
    TranslationPair translationDictionary[DICTIONARY_SIZE] = {
        {"hello", "meow"},
        {"friend", "purr"},
        {"cat", "feline"},
        {"dog", "bark"},
        {"love", "snuggle"},
        {"goodbye", "hiss"},
        {"happy", "pounce"},
        {"sad", "whine"},
        {"food", "munch"},
        {"play", "frolic"}
    };

    char input[MAX_INPUT];
    char* token;
    char* translatedMessage = (char*)malloc(MAX_INPUT * sizeof(char));
    
    if (translatedMessage == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        return 1;
    }

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a phrase in English (type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop on 'exit'
        }

        // Initialize translated message
        strcpy(translatedMessage, "");

        // Tokenize input and translate each word
        token = strtok(input, " ");
        while (token != NULL) {
            char* translatedWord = translateWord(token, translationDictionary);
            strcat(translatedMessage, translatedWord);
            strcat(translatedMessage, " "); // Add a space after each word
            token = strtok(NULL, " ");
        }

        printf("Cat Language: %s\n", translatedMessage);
    }

    free(translatedMessage);
    printf("Thank you for using the Cat Language Translator. Goodbye!\n");
    return 0;
}