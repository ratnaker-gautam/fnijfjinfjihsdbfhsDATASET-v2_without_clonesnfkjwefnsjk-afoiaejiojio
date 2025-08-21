//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 256
#define ALIEN_DICTIONARY_SIZE 26

// Structure to hold Alien language transformations
typedef struct {
    char englishChar;
    char alienChar;
} Translation;

Translation alienDictionary[ALIEN_DICTIONARY_SIZE];
bool initialized = false;

// Function to initialize the dictionary
void initializeDictionary() {
    char englishChars[ALIEN_DICTIONARY_SIZE] = "abcdefghijklmnopqrstuvwxyz";
    char alienChars[ALIEN_DICTIONARY_SIZE] = "vwxyzabcdefghijklmnopqrsteu";
    
    for (int i = 0; i < ALIEN_DICTIONARY_SIZE; i++) {
        alienDictionary[i].englishChar = englishChars[i];
        alienDictionary[i].alienChar = alienChars[i];
    }
    initialized = true;
}

// Function to translate from English to Alien Language
void translateToAlien(char *input, char *output) {
    if (!initialized) {
        printf("Warning: Dictionary not initialized! Attempting to do so now...\n");
        initializeDictionary();
    }

    for (int i = 0; input[i] != '\0'; i++) {
        char currentChar = input[i];
        
        // Lowercase conversion
        if (currentChar >= 'A' && currentChar <= 'Z') {
            currentChar += 32; // Convert uppercase to lowercase
        }

        bool found = false;
        for (int j = 0; j < ALIEN_DICTIONARY_SIZE; j++) {
            if (currentChar == alienDictionary[j].englishChar) {
                output[i] = alienDictionary[j].alienChar;
                found = true;
                break;
            }
        }

        if (!found) {
            output[i] = currentChar; // if character not in dictionary, keep it unchanged
        }
    }
    output[strlen(input)] = '\0'; // Null terminate the output string
}

// Main Function
int main() {
    char englishInput[MAX_LENGTH];
    char alienOutput[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator. Trust nothing, suspect everything!\n");

    while (true) {
        printf("Enter a phrase to translate (or type 'exit' to leave): ");
        fgets(englishInput, MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        size_t length = strlen(englishInput);
        if (length > 0 && englishInput[length - 1] == '\n') {
            englishInput[length - 1] = '\0';
        }

        if (strcmp(englishInput, "exit") == 0) {
            printf("Exiting... But remember, they are watching!\n");
            break;
        }

        printf("Conspiracy Theory Alert! Translating your input...\n");

        translateToAlien(englishInput, alienOutput);

        printf("Translated to Alien Language: %s\n", alienOutput);
    }

    printf("Translation session terminated. But be cautious of shadows!\n");
    return 0;
}