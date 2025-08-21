//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_TRANSLATED_SIZE 200

// Function prototypes
void translateToCatLanguage(const char *input, char *output);
void toUpperCase(char *str);
void printIntro();
void getInput(char *input);

int main() {
    printIntro();
    char input[MAX_INPUT_SIZE];
    char output[MAX_TRANSLATED_SIZE];

    while (1) {
        getInput(input);
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator! Goodbye!\n");
            break;
        }
        translateToCatLanguage(input, output);
        printf("Cat Language Translation: %s\n", output);
    }

    return 0;
}

// Function to translate to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    char catWord[MAX_INPUT_SIZE * 4]; // Up to 4 times longer for translation
    output[0] = '\0'; // Reset output string

    for (size_t i = 0; i < strlen(input); ++i) {
        // Convert to uppercase
        char currentChar = toupper(input[i]);
        
        // Append according to Cat Language rules
        if (isalpha(currentChar)) {
            sprintf(catWord, "%c-meow ", currentChar);
            strcat(output, catWord);
        } else {
            // Non-alphabetic characters are added unchanged
            strncat(output, &currentChar, 1);
            strcat(output, " ");
        }
    }
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to print intro message
void printIntro() {
    printf("Welcome to the Cat Language Translator! Meow! 🐾\n");
    printf("Type any sentence and it will be translated to Cat Language!\n");
    printf("To exit the program, type 'exit'.\n");
    printf("Let's have some fun translating!\n\n");
}

// Function to get user input
void getInput(char *input) {
    printf("Enter your sentence: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}