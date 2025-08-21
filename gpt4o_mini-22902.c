//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100
#define ALIEN_WORD_COUNT 10

// Structure to store an English word and its alien translation
typedef struct {
    char english[20];
    char alien[20];
} Translation;

// Function prototypes
void initializeTranslations(Translation translations[]);
void translateToAlien(const char* input, Translation translations[]);

int main() {
    Translation translations[ALIEN_WORD_COUNT];
    char input[MAX_INPUT_LENGTH];

    // Initialize the translations array
    initializeTranslations(translations);

    printf("Welcome to the Post-Apocalyptic Alien Language Translator!\n");
    printf("--------------------------------------------------------\n");
    printf("Enter a phrase in English to translate to Alien (type 'exit' to quit):\n");

    // Main loop to handle translation requests
    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove the newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting... Stay safe out there!\n");
            break;
        }

        // Translate the input to alien language
        translateToAlien(input, translations);
    }

    return 0;
}

// Initialize known English-to-Alien translations
void initializeTranslations(Translation translations[]) {
    strcpy(translations[0].english, "hello");
    strcpy(translations[0].alien, "zarg");
    
    strcpy(translations[1].english, "friend");
    strcpy(translations[1].alien, "klor");
    
    strcpy(translations[2].english, "enemy");
    strcpy(translations[2].alien, "vork");
    
    strcpy(translations[3].english, "survive");
    strcpy(translations[3].alien, "grift");
    
    strcpy(translations[4].english, "help");
    strcpy(translations[4].alien, "zlan");
    
    strcpy(translations[5].english, "danger");
    strcpy(translations[5].alien, "frik");
    
    strcpy(translations[6].english, "safe");
    strcpy(translations[6].alien, "bliz");
    
    strcpy(translations[7].english, "run");
    strcpy(translations[7].alien, "skrat");
    
    strcpy(translations[8].english, "fight");
    strcpy(translations[8].alien, "torq");
    
    strcpy(translations[9].english, "escape");
    strcpy(translations[9].alien, "shriq");
}

// Translate the input string into an alien language
void translateToAlien(const char* input, Translation translations[]) {
    char* token;
    char* inputCopy = strdup(input); // Duplicate input for tokenization
    char* delimiters = " ,.;!?"; // Delimiters to split words

    printf("In Alien language: ");
    token = strtok(inputCopy, delimiters);
    
    // Process each word in the input
    while (token != NULL) {
        int found = 0;

        for (int i = 0; i < ALIEN_WORD_COUNT; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("[unknown] "); // For untranslatable words
        }

        token = strtok(NULL, delimiters);
    }

    printf("\n");
    free(inputCopy); // Free the duplicated string
}