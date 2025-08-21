//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

typedef struct {
    char english[MAX_WORD_LENGTH];
    char catLanguage[MAX_WORD_LENGTH];
} Translation;

void initializeTranslations(Translation translations[], int *count);
void translatePhrase(const char *phrase, Translation translations[], int count);
void toLowerCase(char *str);

int main() {
    Translation translations[MAX_WORDS];
    int translationCount = 0;
    char input[MAX_INPUT];

    // Initialize translations
    initializeTranslations(translations, &translationCount);

    printf("Welcome to the Cat Language Translator! \n");
    printf("Enter a phrase to translate, or type 'exit' to quit:\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        translatePhrase(input, translations, translationCount);
    }

    printf("Thanks for using the Cat Language Translator!\n");
    return 0;
}

void initializeTranslations(Translation translations[], int *count) {
    strcpy(translations[(*count)++].english, "hello");
    strcpy(translations[(*count)++].catLanguage, "meow");

    strcpy(translations[(*count)++].english, "cat");
    strcpy(translations[(*count)++].catLanguage, "feline");

    strcpy(translations[(*count)++].english, "food");
    strcpy(translations[(*count)++].catLanguage, "munchies");

    strcpy(translations[(*count)++].english, "friend");
    strcpy(translations[(*count)++].catLanguage, "purr-mate");

    strcpy(translations[(*count)++].english, "play");
    strcpy(translations[(*count)++].catLanguage, "paw-some time");

    strcpy(translations[(*count)++].english, "sleep");
    strcpy(translations[(*count)++].catLanguage, "catnap");

    strcpy(translations[(*count)++].english, "love");
    strcpy(translations[(*count)++].catLanguage, "purrfect affection");
}

void translatePhrase(const char *phrase, Translation translations[], int count) {
    char *token;
    char phraseCopy[MAX_INPUT];
    strcpy(phraseCopy, phrase);

    token = strtok(phraseCopy, " ");
    printf("Translation: ");
    while (token != NULL) {
        toLowerCase(token);
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].catLanguage);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("%s ", token); // If not found, keep the original word
        }

        token = strtok(NULL, " ");
    }
    printf("\n");
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}