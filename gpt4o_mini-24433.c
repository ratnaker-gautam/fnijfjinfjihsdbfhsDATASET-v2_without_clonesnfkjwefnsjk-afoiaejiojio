//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_OUTPUT 512

// Function prototypes
char* translateToCatLanguage(const char* input);
void printCatLanguage(const char* catTranslation);

int main() {
    char input[MAX_INPUT];
    char* translation;

    printf("🐾 Welcome to the Cat Language Translator! 🐾\n");
    printf("Enter a sentence in human language and watch the magic happen!\n");
    printf("Type 'exit' to leave the translator. Let's get started! \n");

    while (1) {
        printf("\nYou: ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("🐱 Thanks for using the Cat Translator! Goodbye! 🐾\n");
            break;
        }

        translation = translateToCatLanguage(input);
        printCatLanguage(translation);
        free(translation);
    }

    return 0;
}

// Function to translate input to cat language
char* translateToCatLanguage(const char* input) {
    // Create a buffer for cat language
    char* catTranslation = (char*)malloc(MAX_OUTPUT * sizeof(char));
    if (!catTranslation) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    // Start the translation process, sample rules for translation
    strcpy(catTranslation, "Meow ");

    // Translate each word in the input to a cat sound
    char* word = strtok(input, " ");
    while (word != NULL) {
        if (strcmp(word, "hello") == 0) {
            strcat(catTranslation, "Meow!");
        } else if (strcmp(word, "food") == 0) {
            strcat(catTranslation, "Meow meow!");
        } else if (strcmp(word, "play") == 0) {
            strcat(catTranslation, "Meow purrr!");
        } else if (strcmp(word, "friend") == 0) {
            strcat(catTranslation, "Purr purr!");
        } else {
            strcat(catTranslation, "Meow meow meow!");
        }
        strcat(catTranslation, " ");
        word = strtok(NULL, " ");
    }

    // Add some excitement at the end!
    strcat(catTranslation, "Meowwwwwww!!!");

    return catTranslation;
}

// Function to print the cat language translation
void printCatLanguage(const char* catTranslation) {
    printf("😸 Cat Language: %s\n", catTranslation);
}