//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 10

typedef struct {
    char *english;
    char *catLanguage;
} TranslationEntry;

TranslationEntry dictionary[DICTIONARY_SIZE];

void initializeDictionary() {
    dictionary[0] = (TranslationEntry){"hello", "meow"};
    dictionary[1] = (TranslationEntry){"cat", "feline"};
    dictionary[2] = (TranslationEntry){"dog", "woof"};
    dictionary[3] = (TranslationEntry){"food", "nourishment"};
    dictionary[4] = (TranslationEntry){"friend", "paw-pal"};
    dictionary[5] = (TranslationEntry){"play", "chase"};
    dictionary[6] = (TranslationEntry){"home", "purr-adise"};
    dictionary[7] = (TranslationEntry){"sleep", "nap time"};
    dictionary[8] = (TranslationEntry){"toy", "furry delight"};
    dictionary[9] = (TranslationEntry){"happy", "purrfect"};
}

char *translateToCatLanguage(const char *englishWord) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(dictionary[i].english, englishWord) == 0) {
            return dictionary[i].catLanguage;
        }
    }
    return NULL;
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void translateInput(char *input) {
    char *token = strtok(input, " ");
    while (token != NULL) {
        char *translatedWord = translateToCatLanguage(token);
        if (translatedWord != NULL) {
            printf("%s ", translatedWord);
        } else {
            printf("%s ", token); // If no translation, use original word
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char input[MAX_LENGTH];

    initializeDictionary();

    printf("Welcome to the C Cat Language Translator!\n");
    printf("Type sentences in English, and I will translate them into Cat Language.\n");
    printf("Type 'exit' to quit the translator.\n");

    while (1) {
        printf("\nInput: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        toLowerCase(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        printf("Translation: ");
        translateInput(input);
    }

    printf("Thank you for using the Cat Language Translator! Goodbye!\n");
    return 0;
}