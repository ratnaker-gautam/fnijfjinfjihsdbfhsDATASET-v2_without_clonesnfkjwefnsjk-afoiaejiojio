//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256
#define MAX_WORDS 50
#define MAX_LEN 20

// Structure to hold English to Cat Language translations
typedef struct {
    char english[MAX_LEN];
    char catLanguage[MAX_LEN];
} Translation;

// Function to initialize translations
void initializeTranslations(Translation *translations, int *count) {
    strcpy(translations[*count].english, "hello");
    strcpy(translations[*count].catLanguage, "meow");
    (*count)++;

    strcpy(translations[*count].english, "friend");
    strcpy(translations[*count].catLanguage, "purr-son");
    (*count)++;

    strcpy(translations[*count].english, "food");
    strcpy(translations[*count].catLanguage, "munchies");
    (*count)++;

    strcpy(translations[*count].english, "love");
    strcpy(translations[*count].catLanguage, "tail swish");
    (*count)++;

    strcpy(translations[*count].english, "play");
    strcpy(translations[*count].catLanguage, "paw-tastic");
    (*count)++;
}

// Function to translate English to Cat Language
void translateToCat(const char *input, Translation *translations, int count) {
    char *word;
    char *inputCopy = strdup(input);
    char *delimiter = " ";
    printf("Cat Language Translation: ");

    word = strtok(inputCopy, delimiter);
    while (word != NULL) {
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(word, translations[i].english) == 0) {
                printf("%s ", translations[i].catLanguage);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", word); // If no translation, print the original word.
        }
        word = strtok(NULL, delimiter);
    }
    printf("\n");
    free(inputCopy);
}

// Function to allow user interaction
void userInteraction() {
    char input[MAX_INPUT];
    Translation translations[MAX_WORDS];
    int count = 0;

    initializeTranslations(translations, &count);

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("Enter an English phrase to translate: ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        translateToCat(input, translations, count);
    }

    printf("Thanks for using the Cat Language Translator! Goodbye!\n");
}

int main() {
    userInteraction();
    return 0;
}