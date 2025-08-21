//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

// Struct to represent a translation pair
typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} Translation;

// Function to initialize translations
void initTranslations(Translation translations[], int *count) {
    strcpy(translations[(*count)++].english, "hello");
    strcpy(translations[*count].alien, "zz'vook");
    strcpy(translations[(*count)++].english, "goodbye");
    strcpy(translations[*count].alien, "blek'tar");
    strcpy(translations[(*count)++].english, "please");
    strcpy(translations[*count].alien, "quor'jale");
    strcpy(translations[(*count)++].english, "thank you");
    strcpy(translations[*count].alien, "farn'kli");
    strcpy(translations[(*count)++].english, "yes");
    strcpy(translations[*count].alien, "kee'zar");
    strcpy(translations[(*count)++].english, "no");
    strcpy(translations[*count].alien, "nar'zin");
    strcpy(translations[(*count)++].english, "friend");
    strcpy(translations[*count].alien, "gxar'them");
}

// Function to translate a single word
const char* translate(Translation translations[], int count, const char* word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(translations[i].english, word) == 0) {
            return translations[i].alien;
        }
    }
    return NULL; // Not found
}

// Function to read user input
void readUserInput(char *buffer, size_t size) {
    printf("Enter a word in English to translate to Alien language (type 'exit' to quit): ");
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    Translation translations[MAX_WORDS];
    int translationCount = 0;
    initTranslations(translations, &translationCount);

    char input[MAX_LENGTH];
    printf("Welcome to the Alien Language Translator!\n");

    while (1) {
        readUserInput(input, sizeof(input));
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Farewell!\n");
            break;
        }

        const char* alienWord = translate(translations, translationCount, input);
        
        if (alienWord) {
            printf("The alien translation of '%s' is: %s\n", input, alienWord);
        } else {
            printf("Sorry, the word '%s' is not in the translation dictionary yet.\n", input);
        }
    }

    return 0;
}