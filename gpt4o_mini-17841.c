//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define DICTIONARY_SIZE 10

typedef struct {
    char human[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE] = {
    {"hello", "xorg"},
    {"cat", "flib"},
    {"dog", "plorp"},
    {"thank you", "grathok"},
    {"goodbye", "zlint"},
    {"friend", "varesh"},
    {"yes", "vree"},
    {"no", "nar"},
    {"please", "zoth"},
    {"help", "baff"}
};

void translateToAlien(char *inputWord) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(inputWord, dictionary[i].human) == 0) {
            printf("In Alien language, '%s' is translated to '%s'.\n", inputWord, dictionary[i].alien);
            return;
        }
    }
    printf("Sorry, the word '%s' is not in the alien dictionary.\n", inputWord);
}

void printDictionary() {
    printf("==== Alien Language Dictionary ====\n");
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        printf("Human: %s -> Alien: %s\n", dictionary[i].human, dictionary[i].alien);
    }
    printf("==================================\n");
}

int main() {
    char input[MAX_WORD_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printDictionary();

    while (1) {
        printf("Enter a word in human language (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        translateToAlien(input);
    }

    return 0;
}