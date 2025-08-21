//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 255
#define DICT_SIZE 10

// Structure for English to Cat language dictionary
typedef struct {
    char* english;
    char* cat;
} DictionaryEntry;

// Predefined dictionary for English to Cat language translation
DictionaryEntry dictionary[DICT_SIZE] = {
    {"hello", "meow"},
    {"goodbye", "purr"},
    {"food", "nom nom"},
    {"friend", "paw"},
    {"yes", "mew"},
    {"no", "hiss"},
    {"water", "splash"},
    {"play", "chase"},
    {"sleep", "nap"},
    {"love", "tail wag"},
};

// Function to translate English words to Cat language
void translate(char* input) {
    for (int i = 0; i < DICT_SIZE; i++) {
        if (strcmp(input, dictionary[i].english) == 0) {
            printf("%s ", dictionary[i].cat);
            return;
        }
    }
    printf("%s (unknown) ", input); // If word not in dictionary
}

// Function to read user input and translate
void interactiveTranslation() {
    char input[MAX_LENGTH];
    printf("Enter English words to translate to Cat language (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            break; // Exit on command 'exit'
        }

        char* word = strtok(input, " ");
        while (word != NULL) {
            translate(word);
            word = strtok(NULL, " ");
        }
        printf("\n");
    }
}

// Function to display the available translations
void displayDictionary() {
    printf("\n--- English to Cat Language Dictionary ---\n");
    for (int i = 0; i < DICT_SIZE; i++) {
        printf("%s -> %s\n", dictionary[i].english, dictionary[i].cat);
    }
    printf("------------------------------------------\n");
}

int main() {
    displayDictionary();
    interactiveTranslation();
    return 0;
}