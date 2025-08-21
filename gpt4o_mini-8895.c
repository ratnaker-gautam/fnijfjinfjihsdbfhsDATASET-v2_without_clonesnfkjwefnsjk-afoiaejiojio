//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for array size and alien language
#define MAX_INPUT_SIZE 256
#define MAX_ALIEN_WORDS 100
#define ALIEN_WORD_SIZE 50

// Structure to hold alien language words and their translations
typedef struct {
    char english[ALIEN_WORD_SIZE];
    char alien[ALIEN_WORD_SIZE];
} Translation;

// Function prototypes
void initializeTranslations(Translation *translations, int *count);
void translateToAlien(char *input, Translation *translations, int count);
void printTranslations(Translation *translations, int count);

int main() {
    // Prepare to be amazed!
    printf("Welcome to the Alien Language Translator!\n");
    printf("Prepare yourself for a linguistic shock!\n");

    // Create an array of translations
    Translation translations[MAX_ALIEN_WORDS];
    int translationCount = 0;
    
    // Initialize the translations
    initializeTranslations(translations, &translationCount);

    // Input string from user
    char input[MAX_INPUT_SIZE];
    printf("Enter English words to translate to Alien Language (type 'exit' to end):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator... Take care!\n");
            break;
        }
        
        // Translate to Alien Language
        printf("Translating...\n");
        translateToAlien(input, translations, translationCount);
    }

    // Print all translations created
    printTranslations(translations, translationCount);
    
    return 0;
}

void initializeTranslations(Translation *translations, int *count) {
    // Populate the translation data with shocking words!
    strcpy(translations[*count].english, "hello");
    strcpy(translations[*count].alien, "xlgor");
    (*count)++;

    strcpy(translations[*count].english, "friend");
    strcpy(translations[*count].alien, "znoob");
    (*count)++;
    
    strcpy(translations[*count].english, "planet");
    strcpy(translations[*count].alien, "kalus");
    (*count)++;

    strcpy(translations[*count].english, "water");
    strcpy(translations[*count].alien, "glorp");
    (*count)++;

    strcpy(translations[*count].english, "shock");
    strcpy(translations[*count].alien, "voqra");
    (*count)++;

    strcpy(translations[*count].english, "food");
    strcpy(translations[*count].alien, "grulg");
    (*count)++;

    strcpy(translations[*count].english, "dance");
    strcpy(translations[*count].alien, "flibber");
    (*count)++;

    // Add more translations here as you discover new words!
    strcpy(translations[*count].english, "language");
    strcpy(translations[*count].alien, "trelb");
    (*count)++;
    
    strcpy(translations[*count].english, "happy");
    strcpy(translations[*count].alien, "zibby");
    (*count)++;

    // Limit translations
    if (*count >= MAX_ALIEN_WORDS) {
        printf("OMG! Reached maximum translation capacity!\n");
        exit(EXIT_FAILURE);
    }

    printf("Translations initialized with %d words!\n", *count);
}

void translateToAlien(char *input, Translation *translations, int count) {
    char *token;
    // Tokenize the input string by spaces
    token = strtok(input, " ");
    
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
            printf("%s (Translation not found!) ", token);
        }

        token = strtok(NULL, " ");
    }
    printf("\nWow! Translation completed!\n");
}

void printTranslations(Translation *translations, int count) {
    printf("\n** All Shockingly Translated Words **\n");
    for (int i = 0; i < count; ++i) {
        printf("%s -> %s\n", translations[i].english, translations[i].alien);
    }
    printf("Thank you for using the Alien Language Translator!\n");
}