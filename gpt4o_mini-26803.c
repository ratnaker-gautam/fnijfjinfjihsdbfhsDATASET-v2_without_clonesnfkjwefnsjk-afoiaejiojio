//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 100

// Function prototypes
void translateToCatLanguage(char *input, char *output);
void addCatSuffix(char *word, char *output);
char *strToLower(char *str);

int main() {
    char input[MAX_LEN];
    char translated[MAX_LEN * 2]; // Make room for larger translations

    // Welcoming message
    printf("Welcome to the Cat Language Translator! 🐾\n");
    printf("Please enter a phrase to translate to Cat Language:\n");

    // Taking input from the user
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    // Translating to Cat Language
    translateToCatLanguage(input, translated);

    // Displaying the translation
    printf("Your phrase in Cat Language is: %s\n", translated);
    printf("Thank you for using the Cat Language Translator! 😺\n");

    return 0;
}

// Function to translate English input to Cat Language
void translateToCatLanguage(char *input, char *output) {
    char *token;
    char *delimiters = " ,.!?";
    output[0] = '\0'; // Initialize output string

    // Tokenize the input string
    token = strtok(input, delimiters);
    while (token != NULL) {
        char catWord[MAX_LEN];
        addCatSuffix(token, catWord);

        // Concatenate the translated word to output
        strcat(output, catWord);
        strcat(output, " "); // Add a space for separation

        // Get the next word
        token = strtok(NULL, delimiters);
    }
    
    // Remove the trailing space (if needed)
    if (strlen(output) > 0) {
        output[strlen(output) - 1] = '\0';
    }
}

// Function to add 'meow' suffix to each word
void addCatSuffix(char *word, char *output) {
    char lowerWord[MAX_LEN];
    strToLower(word);

    // Construct the Cat Language word
    snprintf(output, MAX_LEN, "%smeow", lowerWord);
}

// Function to convert string to lowercase
char *strToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
    return str;
}