//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_TRANSLATIONS 100

// Struct to hold the English to Alien translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

// Function to initialize the translations with some sample data
void initializeTranslations(Translation translations[], int *count) {
    strcpy(translations[(*count)++].english, "hello");
    strcpy(translations[(*count)++].alien, "zxylo");
    strcpy(translations[(*count)++].english, "friend");
    strcpy(translations[(*count)++].alien, "athora");
    strcpy(translations[(*count)++].english, "murder");
    strcpy(translations[(*count)++].alien, "krathnox");
    strcpy(translations[(*count)++].english, "detective");
    strcpy(translations[(*count)++].alien, "elthrax");
    strcpy(translations[(*count)++].english, "case");
    strcpy(translations[(*count)++].alien, "vortan");
    strcpy(translations[(*count)++].english, "clue");
    strcpy(translations[(*count)++].alien, "thorpix");
    strcpy(translations[(*count)++].english, "sherlock");
    strcpy(translations[(*count)++].alien, "serok");
}

// Function to translate a given word to the alien language
char* translateWord(char *word, Translation translations[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, translations[i].english) == 0) {
            return translations[i].alien;
        }
    }

    // If the word wasn't found in the translations, return it unchanged
    return word;
}

// Function to handle the translation process
void translateSentence(char *sentence, Translation translations[], int count) {
    char *token = strtok(sentence, " ");
    printf("Translated to Alien Language: ");

    while (token != NULL) {
        char *translatedWord = translateWord(token, translations, count);
        printf("%s ", translatedWord);
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    Translation translations[MAX_TRANSLATIONS];
    int count = 0;

    // Initialize translations
    initializeTranslations(translations, &count);
    
    char input[256];
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Removing the newline character at the end
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        translateSentence(input, translations, count);
    }

    printf("Farewell, dear user! May your investigations be fruitful.\n");
    return 0;
}