//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_INPUT 256
#define MAX_WORDS 50
#define MAX_TRANSLATION 512

typedef struct {
    char *english;
    char *catLang;
} Translation;

Translation dictionary[] = {
    {"hello", "meow"},
    {"friend", "meow meow"},
    {"food", "purr"},
    {"hungry", "meow purr"},
    {"play", "meow meow meow"},
    {"cat", "meow purr meow"},
    {"sleep", "purr purr"},
    {"love", "purr meow"},
    {"home", "meow purr meow purr"},
    {"human", "meow meow purr"},
    {"goodbye", "meow meow"},
    {"help", "meow purr meow"},
    {"yes", "meow purr"},
    {"no", "meow meow"},
    {"happy", "meow purr meow"},
    {"sad", "purr meow"},
    {NULL, NULL} // End of dictionary
};

char *translateToCat(char *input) {
    static char translation[MAX_TRANSLATION];
    strcpy(translation, ""); // Clear previous translation

    char *word = strtok(input, " ");
    while (word != NULL) {
        bool found = false;
        for (int i = 0; dictionary[i].english != NULL; i++) {
            if (strcmp(word, dictionary[i].english) == 0) {
                strcat(translation, dictionary[i].catLang);
                strcat(translation, " ");
                found = true;
                break;
            }
        }
        if (!found) {
            strcat(translation, word); // If no translation, keep the original word
            strcat(translation, " ");
        }
        word = strtok(NULL, " ");
    }

    return translation;
}

void displayWelcomeMessage() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter an English phrase to translate to Cat Language (or 'exit' to quit):\n");
}

int main() {
    char input[MAX_INPUT];

    displayWelcomeMessage();

    while (true) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        char *translation = translateToCat(input);
        printf("Cat Language: %s\n", translation);
    }

    return 0;
}