//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define CAT_LANG "Meow!"

typedef struct {
    char original[MAX_LENGTH];
    char cat_translation[MAX_LENGTH];
} Translation;

Translation translations[] = {
    {"hello", "meowww"},
    {"how are you?", "meow meow?"},
    {"goodbye", "meow-bye"},
    {"friend", "meowster"},
    {"cat", "meow meow"},
    {"love", "meow <3"},
    {"food", "meow-nom"},
    {"play", "meow fun"},
    {"home", "purr-lace"},
    {"sleep", "meow-snooze"},
    {"rain", "meow drops"},
    {"sunshine", "meowshine"},
    {"happy", "meow-joy"},
    {"sad", "meow-sorrow"},
    {"funny", "meow-larious"}
};

int translationCount = sizeof(translations) / sizeof(translations[0]);

void printWelcomeMessage() {
    printf("Welcome to the C Cat Language Translator!\n");
    printf("You can translate your messages into 'Cat Language'.\n");
    printf("Type 'quit' to exit the program.\n");
}

void translateToCatLanguage(const char *input) {
    for (int i = 0; i < translationCount; i++) {
        if (strcmp(translations[i].original, input) == 0) {
            printf("Translation: %s\n", translations[i].cat_translation);
            return;
        }
    }
    printf("Sorry, I don't know how to say '%s' in Cat Language.\n", input);
}

int main() {
    char userInput[MAX_LENGTH];

    printWelcomeMessage();

    while (1) {
        printf("Enter a word or phrase to translate: ");
        fgets(userInput, sizeof(userInput), stdin);

        // Remove trailing newline character from user input if present
        size_t len = strlen(userInput);
        if (len > 0 && userInput[len - 1] == '\n') {
            userInput[len - 1] = '\0';
        }

        if (strcmp(userInput, "quit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        translateToCatLanguage(userInput);
    }

    return 0;
}