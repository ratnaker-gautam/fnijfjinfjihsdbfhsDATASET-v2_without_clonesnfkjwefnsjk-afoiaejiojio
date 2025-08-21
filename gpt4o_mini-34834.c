//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Alien language translations defined in a structure
typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} Translation;

// Function to initialize translations
void initializeTranslations(Translation *translations, int *count) {
    strcpy(translations[(*count)++].english, "hello");
    strcpy(translations[(*count)++].alien, "zarg");
    
    strcpy(translations[(*count)++].english, "world");
    strcpy(translations[(*count)++].alien, "blip");
    
    strcpy(translations[(*count)++].english, "friend");
    strcpy(translations[(*count)++].alien, "glorf");
    
    strcpy(translations[(*count)++].english, "food");
    strcpy(translations[(*count)++].alien, "snark");
    
    strcpy(translations[(*count)++].english, "water");
    strcpy(translations[(*count)++].alien, "plonk");

    strcpy(translations[(*count)++].english, "help");
    strcpy(translations[(*count)++].alien, "groknak");
    
    strcpy(translations[(*count)++].english, "yes");
    strcpy(translations[(*count)++].alien, "bloop");
    
    strcpy(translations[(*count)++].english, "no");
    strcpy(translations[(*count)++].alien, "vork");
    
    strcpy(translations[(*count)++].english, "love");
    strcpy(translations[(*count)++].alien, "blorg");
    
    strcpy(translations[(*count)++].english, "peace");
    strcpy(translations[(*count)++].alien, "qwirp");
}

// Function to translate English to Alien language
void translateToAlien(char *input, Translation *translations, int count) {
    char *token = strtok(input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation exists
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to take user input and translate
void userInputAndTranslate(Translation *translations, int count) {
    char input[MAX_LENGTH * 10]; // Maximum allowable input length
    printf("Enter a sentence in English to translate to Alien language:\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
    printf("Translation: ");
    translateToAlien(input, translations, count);
}

// Function to display the available translations
void displayTranslations(Translation *translations, int count) {
    printf("\nAvailable translations:\n");
    for (int i = 0; i < count; i++) {
        printf("%s -> %s\n", translations[i].english, translations[i].alien);
    }
}

int main() {
    Translation translations[50]; // Array to hold translations
    int count = 0;

    initializeTranslations(translations, &count); // Setup translations

    displayTranslations(translations, count); // Displaying available translations

    userInputAndTranslate(translations, count); // User input for translation

    return 0;
}