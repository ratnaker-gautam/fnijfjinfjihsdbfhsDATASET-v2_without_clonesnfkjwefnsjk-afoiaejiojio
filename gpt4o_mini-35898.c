//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256
#define DICTIONARY_SIZE 10

// Structure to hold Cat Language translations
typedef struct {
    char* english;
    char* catLang;
} Translation;

// A hard-coded dictionary for simple translations
Translation dictionary[DICTIONARY_SIZE] = {
    {"hello", "meow"},
    {"friend", "purr"},
    {"food", "munch"},
    {"play", "chase"},
    {"sleep", "snooze"},
    {"water", "splish"},
    {"home", "lair"},
    {"yes", "yow"},
    {"no", "hiss"},
    {"goodbye", "paw"},
};

// Function to translate English to Cat Language
const char* translateToCatLang(const char* input) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(input, dictionary[i].english) == 0) {
            return dictionary[i].catLang;
        }
    }
    return "unknown";
}

int main() {
    char input[MAX_LEN];

    printf("Welcome to the Cat Language Translator!\n");
    printf("You can type in English words and I will translate them to Cat Language.\n");
    printf("Type 'exit' to quit the translator.\n");

    while (1) {
        printf("\nEnter an English word: ");
        fgets(input, MAX_LEN, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcasecmp(input, "exit") == 0) {
            printf("Thanks for using the Cat Language Translator. Goodbye!\n");
            break;
        }

        // Translate the input to Cat Language
        const char* translation = translateToCatLang(input);
        printf("In Cat Language: %s\n", translation);
    }

    return 0;
}