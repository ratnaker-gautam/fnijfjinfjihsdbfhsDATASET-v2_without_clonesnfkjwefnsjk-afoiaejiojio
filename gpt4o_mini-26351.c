//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 20
#define MAX_INPUT_LEN 256
#define MAX_TRANSLATIONS 100

// Structure to hold the translation pair (English to Alien)
typedef struct {
    char english[MAX_WORD_LEN];
    char alien[MAX_WORD_LEN];
} Translation;

// Function Declarations
void loadTranslations(Translation translations[], int *count);
void translateToAlien(const char *input, Translation translations[], int count);
void toLowerCase(char *str);

int main() {
    Translation translations[MAX_TRANSLATIONS];
    int translationCount = 0;

    // Load translations from file
    loadTranslations(translations, &translationCount);

    char input[MAX_INPUT_LEN];
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (or type 'exit' to quit):\n");

    while (1) {
        // Get user input
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Alien Language Translator. Goodbye!\n");
            break;
        }
        
        // Translate to Alien Language
        translateToAlien(input, translations, translationCount);
    }

    return 0;
}

void loadTranslations(Translation translations[], int *count) {
    // Here we can define a static list of translations
    // In a real application, this might read from a file or database
    // For simplicity, we will define a few translations directly in the code

    strcpy(translations[0].english, "hello");
    strcpy(translations[0].alien, "grok");

    strcpy(translations[1].english, "world");
    strcpy(translations[1].alien, "plorx");

    strcpy(translations[2].english, "friend");
    strcpy(translations[2].alien, "zarquon");

    strcpy(translations[3].english, "goodbye");
    strcpy(translations[3].alien, "farfl");

    strcpy(translations[4].english, "language");
    strcpy(translations[4].alien, "vocabulon");

    *count = 5; // Total number of translations
}

void translateToAlien(const char *input, Translation translations[], int count) {
    char *token;
    char inputCopy[MAX_INPUT_LEN];
    strcpy(inputCopy, input);

    printf("Translation in Alien Language:\n");

    // Tokenize input string by whitespace
    token = strtok(inputCopy, " ");
    while (token != NULL) {
        char alienTranslation[MAX_WORD_LEN];
        strcpy(alienTranslation, token);
        toLowerCase(alienTranslation); // Convert token to lower case for matching

        // Flag to check if we found a translation
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(translations[i].english, alienTranslation) == 0) {
                printf("%s ", translations[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            // If no translation found, just print the original word
            printf("%s ", token);
        }

        // Move to next token
        token = strtok(NULL, " ");
    }
    printf("\n");
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}