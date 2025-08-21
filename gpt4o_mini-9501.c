//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_ALIEN_WORDS 100

// Structure to hold the mapping of human words to alien words
typedef struct {
    char human[MAX_WORD_LEN];
    char alien[MAX_WORD_LEN];
} Translation;

// Function prototypes
void initializeTranslations(Translation translations[], int *count);
void translateText(const char *inputText, Translation translations[], int count);
void addTranslation(Translation translations[], int *count, const char *humanWord, const char *alienWord);

int main() {
    Translation translations[MAX_ALIEN_WORDS];
    int translationCount = 0;

    // Initialize translations
    initializeTranslations(translations, &translationCount);

    char inputText[500];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter the text to translate (end with 'exit'):\n");
    
    while (1) {
        // Get user input
        fgets(inputText, sizeof(inputText), stdin);
        
        // Check for exit condition
        if (strncmp(inputText, "exit", 4) == 0) {
            printf("Exiting the translator. Farewell, Earthling!\n");
            break;
        }

        // Translate the text
        translateText(inputText, translations, translationCount);
    }
    
    return 0;
}

void initializeTranslations(Translation translations[], int *count) {
    // Adding some initial translations
    addTranslation(translations, count, "hello", "grok");
    addTranslation(translations, count, "world", "thlup");
    addTranslation(translations, count, "friend", "plok");
    addTranslation(translations, count, "goodbye", "zirka");
    addTranslation(translations, count, "please", "thukka");
    addTranslation(translations, count, "thank you", "shreeba");
}

void addTranslation(Translation translations[], int *count, const char *humanWord, const char *alienWord) {
    if (*count < MAX_ALIEN_WORDS) {
        strncpy(translations[*count].human, humanWord, MAX_WORD_LEN);
        strncpy(translations[*count].alien, alienWord, MAX_WORD_LEN);
        (*count)++;
    } else {
        printf("Translation limit reached!\n");
    }
}

void translateText(const char *inputText, Translation translations[], int count) {
    char *word;
    char translatedText[500] = "";
    char delimiter[] = " \n";

    // Duplicate inputText because strtok modifies the string
    char *inputCopy = strdup(inputText);
    
    word = strtok(inputCopy, delimiter);
    while (word != NULL) {
        int found = 0;
        
        // Search for the word in the translations
        for (int i = 0; i < count; i++) {
            if (strcmp(word, translations[i].human) == 0) {
                strcat(translatedText, translations[i].alien);
                strcat(translatedText, " ");
                found = 1;
                break;
            }
        }
        
        // If no translation is found, keep the original word
        if (!found) {
            strcat(translatedText, word);
            strcat(translatedText, " ");
        }

        // Move to the next word
        word = strtok(NULL, delimiter);
    }

    printf("Translated text: %s\n", translatedText);
    free(inputCopy);  // Free the duplicated string
}