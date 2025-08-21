//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PHRASE_LENGTH 256
#define MAX_WORDS_PER_PHRASE 50
#define MAX_WORD_LENGTH 20

// Define structure for word translation
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

// Function prototypes
void initializeTranslations(Translation translations[], int *numTranslations);
void translatePhrase(char *phrase, Translation translations[], int numTranslations);
void toAlienWord(char *word, Translation translations[], int numTranslations, char *alienWord);

int main() {
    Translation translations[MAX_WORDS_PER_PHRASE];
    int numTranslations = 0;
    
    // Initialize translations
    initializeTranslations(translations, &numTranslations);

    char phrase[MAX_PHRASE_LENGTH];
    printf("Enter a phrase in English to translate to Alien Language (exit to quit):\n");

    while (1) {
        printf("> ");
        fgets(phrase, MAX_PHRASE_LENGTH, stdin);

        // Remove newline character if present
        phrase[strcspn(phrase, "\n")] = 0;

        if (strcmp(phrase, "exit") == 0) {
            break;
        }

        printf("Alien Translation: ");
        translatePhrase(phrase, translations, numTranslations);
        printf("\n");
    }

    return 0;
}

// Initialize the translation data
void initializeTranslations(Translation translations[], int *numTranslations) {
    strcpy(translations[(*numTranslations)++].english, "hello");
    strcpy(translations[*numTranslations - 1].alien, "greeton");
    
    strcpy(translations[(*numTranslations)++].english, "world");
    strcpy(translations[*numTranslations - 1].alien, "universia");
    
    strcpy(translations[(*numTranslations)++].english, "friend");
    strcpy(translations[*numTranslations - 1].alien, "comradia");
    
    strcpy(translations[(*numTranslations)++].english, "star");
    strcpy(translations[*numTranslations - 1].alien, "lumina");
    
    strcpy(translations[(*numTranslations)++].english, "food");
    strcpy(translations[*numTranslations - 1].alien, "nourishi");
    
    strcpy(translations[(*numTranslations)++].english, "water");
    strcpy(translations[*numTranslations - 1].alien, "aqualis");
    
    strcpy(translations[(*numTranslations)++].english, "love");
    strcpy(translations[*numTranslations - 1].alien, "amoria");
    
    // You can add more translations here
}

// Translate a phrase into Alien Language
void translatePhrase(char *phrase, Translation translations[], int numTranslations) {
    char *token = strtok(phrase, " ");
    char alienWord[MAX_WORD_LENGTH];

    while (token != NULL) {
        toAlienWord(token, translations, numTranslations, alienWord);
        printf("%s ", alienWord);
        token = strtok(NULL, " ");
    }
}

// Convert a single English word to Alien Language
void toAlienWord(char *word, Translation translations[], int numTranslations, char *alienWord) {
    for (int i = 0; i < numTranslations; i++) {
        if (strcasecmp(word, translations[i].english) == 0) {
            strcpy(alienWord, translations[i].alien);
            return;
        }
    }
    // If no translation is found, return the original word
    strcpy(alienWord, word);
}