//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// Struct to hold the mappings
typedef struct {
    char *english;
    char *cat;
} DictionaryEntry;

DictionaryEntry dictionary[] = {
    {"hello", "meow"},
    {"goodbye", "purr"},
    {"friend", "nuzzle"},
    {"food", "chomp"},
    {"play", "paw"},
    {"sleep", "zzz"},
    {"yes", "purr purr"},
    {"no", "hiss"},
    {"water", "splash"},
    {"cat", "feline"},
    {"love", "purr purr purr"},
    {"home", "kitten den"},
    {"bathe", "lick lick"},
    {"dance", "twirl"},
    {"chase", "zoom"},
    {"bark", "growl"},
    {"quiet", "shhh"},
    {"happy", "purr"},
    {"angry", "growl hiss"},
    {"help", "meow meow"},
    {"human", "two-leg"},
    {"toy", "claw-er"},
    {"bird", "tweet"},
    {"mouse", "squeak"},
    {"scratch", "claw"},
    {"nap", "doze"},
    {"cuddle", "snuggle"},
    {"vet", "ouch"},
    {"joke", "feline pun"},
    {"dream", "feline fantasy"}
};

#define DICTIONARY_SIZE (sizeof(dictionary) / sizeof(DictionaryEntry))

// Function to translate English to Cat language
char* translateToCat(const char *input) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(input, dictionary[i].english) == 0) {
            return dictionary[i].cat;
        }
    }
    return NULL; // Not found
}

// Function to handle user input and output results
void handleInput() {
    char input[MAX_LENGTH];
    printf("Welcome to the Cat Language Translator! \n");
    printf("Type an English word or phrase (or 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove trailing newline
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator! Goodbye!\n");
            break;
        }

        char *translation = translateToCat(input);
        
        if (translation) {
            printf("Cat Language: %s\n", translation);
        } else {
            printf("Translation not found for: %s\n", input);
        }
    }
}

// Main function
int main() {
    handleInput();
    return 0;
}