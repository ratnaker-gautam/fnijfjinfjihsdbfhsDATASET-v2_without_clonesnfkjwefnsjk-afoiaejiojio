//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024
#define DICTIONARY_SIZE 10

typedef struct {
    char* english;
    char* catLang;
} DictionaryEntry;

// A simple dictionary for English to Cat Language translation
DictionaryEntry dictionary[DICTIONARY_SIZE] = {
    {"hello", "meow"},
    {"cat", "purr"},
    {"dog", "woof"},
    {"friend", "furry"},
    {"food", "munch"},
    {"play", "paw"},
    {"sleep", "curl"},
    {"love", "nuzzle"},
    {"happy", "pounce"},
    {"no", "hiss"}
};

// Function to translate English to Cat Language
char* translateToCat(const char* english) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(english, dictionary[i].english) == 0) {
            return dictionary[i].catLang;
        }
    }
    return "unknown";
}

// Function to process user input and translate it
void processInput() {
    char input[MAX_LENGTH];
    printf("Welcome to the Cat Language Translator!\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter a word in English: ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the program. Meow!\n");
            break;
        }

        char* translation = translateToCat(input);
        printf("In Cat Language, '%s' translates to: %s\n", input, translation);
    }
}

// Main function
int main() {
    processInput();
    return 0;
}