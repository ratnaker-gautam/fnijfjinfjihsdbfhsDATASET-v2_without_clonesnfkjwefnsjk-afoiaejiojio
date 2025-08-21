//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function prototypes
void translateToCatLanguage(const char *input, char *output);
void handleSpecialCases(const char *word, char *translatedWord);

int main() {
    char input[256];
    char translated[512];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a sentence in English (type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Meow!\n");
            break;
        }

        translateToCatLanguage(input, translated);
        printf("Translated: %s\n", translated);
    }

    return 0;
}

void translateToCatLanguage(const char *input, char *output) {
    char *word;
    char translatedWord[64];
    char temp[512];
    int length = 0;

    strcpy(temp, input); // Copy input into temp for tokenization

    // Tokenize input based on spaces
    word = strtok(temp, " ");
    while (word != NULL) {
        handleSpecialCases(word, translatedWord);
        strcat(output, translatedWord); // Append to output
        strcat(output, " "); // Add space between words

        length += strlen(translatedWord) + 1; // Calculate new length
        word = strtok(NULL, " "); // Get next word
    }

    // Remove the trailing space
    if (length > 0) {
        output[length - 1] = '\0'; // Null-terminate the output string
    }
}

void handleSpecialCases(const char *word, char *translatedWord) {
    if (strcmp(word, "hello") == 0) {
        strcpy(translatedWord, "meow meow");
    } else if (strcmp(word, "friend") == 0) {
        strcpy(translatedWord, "furry friend meow");
    } else if (strcmp(word, "food") == 0) {
        strcpy(translatedWord, "yummy meow");
    } else if (strcmp(word, "play") == 0) {
        strcpy(translatedWord, "let's pounce meow");
    } else if (strcmp(word, "cat") == 0) {
        strcpy(translatedWord, "cat meow");
    } else {
        // Standard translation: append "meow"
        snprintf(translatedWord, 64, "%smeow", word);
    }
}