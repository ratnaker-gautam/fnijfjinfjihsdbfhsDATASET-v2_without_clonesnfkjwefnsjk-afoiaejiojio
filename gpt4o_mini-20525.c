//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define WORD_LENGTH 50

// Structure to hold English-Alien word mappings
typedef struct {
    char english[WORD_LENGTH];
    char alien[WORD_LENGTH];
} DictionaryEntry;

// Function to translate English to Alien Language
void translateToAlien(char *input, DictionaryEntry *dictionary, int dictSize) {
    char *word = strtok(input, " ");
    while (word != NULL) {
        int found = 0;
        for (int i = 0; i < dictSize; i++) {
            if (strcmp(word, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", word); // If no translation found, output the original word
        }
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    DictionaryEntry dictionary[MAX_WORDS] = {
        {"hello", "Zylox"},
        {"world", "Thraza"},
        {"friend", "Glinth"},
        {"alien", "Kraxl"},
        {"time", "Frosk"},
        {"life", "Talnu"},
        {"code", "Jalor"},
        {"language", "Drajax"},
        {"computer", "Fynok"},
        {"happy", "Vurto"}
    };

    int dictSize = 10; // Number of entries in the dictionary
    char input[256];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English, or type 'exit' to quit:\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break; 
        }

        // Translate input to Alien Language
        printf("Translated to Alien Language: ");
        translateToAlien(input, dictionary, dictSize);
    }

    printf("Thank you for using the Alien Language Translator. Goodbye!\n");
    return 0;
}