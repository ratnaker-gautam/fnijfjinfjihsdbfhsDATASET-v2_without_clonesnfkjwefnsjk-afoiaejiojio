//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 30
#define MAX_INPUT_LENGTH 256
#define DICTIONARY_SIZE 10

// Cat Language dictionary
char *englishWords[DICTIONARY_SIZE] = {
    "hello", "friend", "cat", "dog", "food",
    "play", "sleep", "love", "fun", "happy"
};

char *catWords[DICTIONARY_SIZE] = {
    "meow", "paws", "feline", "woof", "munch",
    "pounce", "snooze", "purr", "playtime", "joy"
};

void translateToCatLanguage(char *input) {
    char *token = strtok(input, " ");
    printf("Cat Language Translation:\n");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcasecmp(token, englishWords[i]) == 0) {
                printf("%s ", catWords[i]);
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

void intro() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Translate your English phrases into Cat Language!\n");
    printf("Here's a list of words that will be translated:\n");
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        printf(" - %s -> %s\n", englishWords[i], catWords[i]);
    }
    printf("Feel free to type anything you want (type 'exit' to quit).\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];

    intro();
    
    while (1) {
        printf("\nEnter a phrase in English: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if exists
        input[strcspn(input, "\n")] = 0;

        if (strcasecmp(input, "exit") == 0) {
            printf("Goodbye! Come back for more cat translations!\n");
            break;
        }

        translateToCatLanguage(input);
    }

    return 0;
}