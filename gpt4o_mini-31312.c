//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 256

// Function to convert a string to lowercase for consistency
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to translate English phrases to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    strcpy(output, "Meow! "); // Start with a cheerful 'Meow!'
    
    // Checking for the presence of certain words to translate
    if (strstr(input, "hello")) {
        strcat(output, "Purr... ");
    } 
    if (strstr(input, "friend")) {
        strcat(output, "Meowster! ");
    }
    if (strstr(input, "food")) {
        strcat(output, "Yummy meow! ");
    }
    if (strstr(input, "play")) {
        strcat(output, "Let's pounce! ");
    }
    if (strstr(input, "sleep")) {
        strcat(output, "Zzzz... ");
    }
    if (strstr(input, "love")) {
        strcat(output, "Purrfect! ");
    }
    if (strstr(input, "cat")) {
        strcat(output, "Fellow feline! ");
    }
    
    // If no relevant words found, just keep it cheerful!
    if (strcmp(output, "Meow! ") == 0) {
        strcat(output, "Let's play! ");
    }
}

// Main function to handle user input and output the translation
int main() {
    char input[MAX_BUFFER];
    char output[MAX_BUFFER];

    printf("Welcome to the C Cat Language Translator! 😺\n");
    
    while (1) {
        printf("\nEnter a phrase in English (type 'exit' to quit): ");
        fgets(input, MAX_BUFFER, stdin);
        
        // Removing newline character from fgets
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Meow you later! 🐾\n");
            break;
        }

        // Convert input to lowercase 
        toLowercase(input);

        // Translate the phrase to Cat Language
        translateToCatLanguage(input, output);
        
        // Display the translated output
        printf("In Cat Language: %s\n", output);
    }

    return 0;
}