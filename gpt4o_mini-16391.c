//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define DICTIONARY_SIZE 10

typedef struct {
    char *english_word;
    char *cat_word;
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE] = {
    {"hello", "meow"},
    {"cat", "purr"},
    {"dog", "bark"},
    {"food", "yum"},
    {"friend", "paws"},
    {"love", "whiskers"},
    {"run", "chase"},
    {"play", "jump"},
    {"sleep", "dream"},
    {"happy", "feline"}
};

void translate_to_cat(char *input) {
    char *token;
    char *delimiter = " ";
    
    token = strtok(input, delimiter);
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, dictionary[i].english_word) == 0) {
                printf("%s ", dictionary[i].cat_word);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // Print the original word if not found
        }
        token = strtok(NULL, delimiter);
    }
    printf("\n");
}

void display_instructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Translate your English words into Cat language.\n");
    printf("Type 'exit' to quit the translator.\n");
}

int main() {
    char input[MAX_LENGTH];
    
    display_instructions();
    
    while (1) {
        printf("Enter your sentence: ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0; 
        
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        printf("In Cat language: ");
        translate_to_cat(input);
    }
    
    return 0;
}