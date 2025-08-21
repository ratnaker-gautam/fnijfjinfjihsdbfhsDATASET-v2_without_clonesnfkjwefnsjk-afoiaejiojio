//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSLATIONS 100
#define MAX_WORD_LENGTH 30

typedef struct {
    char *englishWord;
    char *alienWord;
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translationCount = 0;

void addTranslation(const char *english, const char *alien) {
    if (translationCount < MAX_TRANSLATIONS) {
        translations[translationCount].englishWord = strdup(english);
        translations[translationCount].alienWord = strdup(alien);
        translationCount++;
        printf("Added translation: %s -> %s\n", english, alien);
    } else {
        printf("Translation limit reached!\n");
    }
}

char* translate(const char *word) {
    for (int i = 0; i < translationCount; i++) {
        if (strcmp(translations[i].englishWord, word) == 0) {
            return translations[i].alienWord;
        }
    }
    return NULL;  // If not found
}

void loadTranslations() {
    addTranslation("hello", "zorble");
    addTranslation("world", "grune");
    addTranslation("alien", "flibble");
    addTranslation("language", "snoodle");
    addTranslation("translator", "quibble");
    addTranslation("friend", "blorpt");
    addTranslation("love", "xintar");
    addTranslation("code", "dribble");
    addTranslation("computer", "nubnorp");
    addTranslation("earth", "vortak");
}

void freeTranslations() {
    for (int i = 0; i < translationCount; i++) {
        free(translations[i].englishWord);
        free(translations[i].alienWord);
    }
}

void printAllTranslations() {
    printf("All translations:\n");
    for (int i = 0; i < translationCount; i++) {
        printf("  %s -> %s\n", translations[i].englishWord, translations[i].alienWord);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *translatedWord;

    // Load initial translations
    loadTranslations();

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type 'exit' to quit.\n");
    
    while (1) {
        printf("Enter an English word to translate: ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        translatedWord = translate(input);
        if (translatedWord) {
            printf("The alien translation of '%s' is: %s\n", input, translatedWord);
        } else {
            printf("Sorry, no translation found for '%s'.\n", input);
        }
    }

    // Clean up translations
    freeTranslations();

    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}