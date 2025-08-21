//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_TRANSLATIONS 100

// Structure to hold the English to Cat language translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} Translation;

// Function prototypes
void initializeTranslations(Translation translations[], int *count);
void translateToCat(const Translation translations[], int count);
void toLowerCase(char str[]);

int main() {
    Translation translations[MAX_TRANSLATIONS];
    int translationCount = 0;

    initializeTranslations(translations, &translationCount);
    translateToCat(translations, translationCount);

    return 0;
}

// Function to initialize translations
void initializeTranslations(Translation translations[], int *count) {
    // Sample translations
    strcpy(translations[(*count)++].english, "hello");
    strcpy(translations[(*count)++].cat, "meow");

    strcpy(translations[(*count)++].english, "goodbye");
    strcpy(translations[(*count)++].cat, "mew");

    strcpy(translations[(*count)++].english, "friend");
    strcpy(translations[(*count)++].cat, "purr");

    strcpy(translations[(*count)++].english, "food");
    strcpy(translations[(*count)++].cat, "nom");

    strcpy(translations[(*count)++].english, "play");
    strcpy(translations[(*count)++].cat, "paw");

    strcpy(translations[(*count)++].english, "sleep");
    strcpy(translations[(*count)++].cat, "snore");

    strcpy(translations[(*count)++].english, "love");
    strcpy(translations[(*count)++].cat, "lick");

    strcpy(translations[(*count)++].english, "water");
    strcpy(translations[(*count)++].cat, "splash");

    strcpy(translations[(*count)++].english, "home");
    strcpy(translations[(*count)++].cat, "nook");

    strcpy(translations[(*count)++].english, "human");
    strcpy(translations[(*count)++].cat, "hooman");
}

// Function to translate given input to cat language
void translateToCat(const Translation translations[], int count) {
    char input[256];
    printf("Enter a sentence in English to translate to Cat language (type 'exit' to quit):\n");

    while (1) {
        // Read user input
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Convert input to lowercase for case-insensitive matching
        char lowerInput[256];
        strcpy(lowerInput, input);
        toLowerCase(lowerInput);

        // Tokenize the input by spaces
        char *token = strtok(lowerInput, " ");
        printf("Translation: ");
        int foundTranslation = 0;

        // Process each token
        while (token != NULL) {
            int found = 0;

            // Search for translation
            for (int i = 0; i < count; i++) {
                if (strcmp(token, translations[i].english) == 0) {
                    printf("%s ", translations[i].cat);
                    found = 1;
                    foundTranslation = 1;
                    break;
                }
            }

            // If no translation was found, keep the original word
            if (!found) {
                printf("%s ", token);
            }

            token = strtok(NULL, " ");
        }

        // Feedback if no word was translated
        if (!foundTranslation) {
            printf("(No translations found)");
        }

        printf("\n");
    }
}

// Function to convert string to lowercase
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}