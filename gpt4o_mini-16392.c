//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alien language dictionary structure
typedef struct {
    char english[30];
    char alien[30];
} DictionaryEntry;

// Function prototypes
void initializeDictionary(DictionaryEntry *dict);
void translateToAlien(const char *input, const DictionaryEntry *dict, int dictSize);
void printTranslation(const char *translation);

// Main function
int main() {
    DictionaryEntry dictionary[10];
    char input[256];

    // Initialize the alien dictionary
    initializeDictionary(dictionary);

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter English text to translate (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Until next time, human!\n");
            break;
        }

        translateToAlien(input, dictionary, 10);
    }

    return 0;
}

// Function to initialize the translation dictionary
void initializeDictionary(DictionaryEntry *dict) {
    strcpy(dict[0].english, "hello");
    strcpy(dict[0].alien, "zogggle");
    
    strcpy(dict[1].english, "world");
    strcpy(dict[1].alien, "frondal");
    
    strcpy(dict[2].english, "friend");
    strcpy(dict[2].alien, "sklorn");
    
    strcpy(dict[3].english, "translate");
    strcpy(dict[3].alien, "gorpin");
    
    strcpy(dict[4].english, "language");
    strcpy(dict[4].alien, "blibble");
    
    strcpy(dict[5].english, "computer");
    strcpy(dict[5].alien, "quarmac");
    
    strcpy(dict[6].english, "program");
    strcpy(dict[6].alien, "driplox");
    
    strcpy(dict[7].english, "alien");
    strcpy(dict[7].alien, "blorx");
    
    strcpy(dict[8].english, "human");
    strcpy(dict[8].alien, "klort");
    
    strcpy(dict[9].english, "translator");
    strcpy(dict[9].alien, "wuglynt");
}

// Function to translate English input to Alien
void translateToAlien(const char *input, const DictionaryEntry *dict, int dictSize) {
    char *token;
    char translation[256] = "";
    char temp[256];

    // Tokenize the input string
    strcpy(temp, input);
    token = strtok(temp, " ");

    while (token != NULL) {
        int found = 0;

        // Compare each token with the dictionary
        for (int i = 0; i < dictSize; i++) {
            if (strcasecmp(token, dict[i].english) == 0) {
                strcat(translation, dict[i].alien);
                strcat(translation, " ");
                found = 1;
                break;
            }
        }

        // If no translation found, keep the original word
        if (!found) {
            strcat(translation, token);
            strcat(translation, " ");
        }

        token = strtok(NULL, " ");
    }

    printTranslation(translation);
}

// Function to print the translated string
void printTranslation(const char *translation) {
    printf("Translated to Alien Language: %s\n", translation);
}