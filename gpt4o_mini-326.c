//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Enthusiastic Cat Language Translator

#define MAX_INPUT 256
#define MAX_WORDS 50
#define MAX_CAT_WORD 20

// List of common English phrases and their Cat Language translations
const char *english_words[MAX_WORDS] = {
    "hello",
    "goodbye",
    "thank you",
    "please",
    "yes",
    "no",
    "cat",
    "happy",
    "food",
    "friend"
};

const char *cat_words[MAX_WORDS] = {
    "meow",
    "mew",
    "purr",
    "hiss",
    "nya",
    "neko",
    "paw",
    "chirp",
    "munch",
    "whiskers"
};

// Function to translate English to Cat Language
void translate_to_cat(const char *input) {
    char buffer[MAX_INPUT];
    strcpy(buffer, input);

    char *word = strtok(buffer, " ");
    printf("Cat Language Translation: ");
    
    while (word != NULL) {
        int found = 0;
        
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcasecmp(word, english_words[i]) == 0) {
                printf("%s ", cat_words[i]);
                found = 1;
                break;
            }
        }
        
        if (!found) {
            printf("%s ", word);  // If no translation, keep the original word
        }

        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Grateful Cat Language Translator!\n");
    printf("Enter your English phrases and I will happily translate them into Cat Language!\n");
    printf("Type 'exit' to leave. Let's get started!\n");

    // Loop for continuous input
    while (1) {
        printf("You: ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline character from input if present
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcasecmp(input, "exit") == 0) {
            printf("The kitty thanks you for the conversation! Goodbye!\n");
            break;
        }

        // Translate the input to cat language
        translate_to_cat(input);
    }

    return 0;
}