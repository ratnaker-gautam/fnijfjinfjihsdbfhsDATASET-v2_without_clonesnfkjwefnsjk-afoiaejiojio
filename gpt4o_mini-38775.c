//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TRANSLATIONS 20

// Function to translate English to Cat Language
char* translateToCat(char* input) {
    // Define translation table
    const char* englishWords[MAX_TRANSLATIONS] = {
        "hello", "goodbye", "food", "water", "play", "sleep", "friend", "love", "bad", "good"
    };
    
    const char* catWords[MAX_TRANSLATIONS] = {
        "meow", "purr", "munch", "drip", "toss", "nap", "whisker", "paws", "hiss", "purrrfect"
    };

    static char translated[MAX_INPUT_SIZE];
    translated[0] = '\0'; // Initialize empty string

    // Tokenize input
    char* token = strtok(input, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < MAX_TRANSLATIONS; i++) {
            if (strcasecmp(token, englishWords[i]) == 0) {
                strcat(translated, catWords[i]);
                strcat(translated, " "); // Append space
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translated, token); // Retain the word if no translation found
            strcat(translated, " "); // Append space
        }
        token = strtok(NULL, " ");
    }
    return translated;
}

// Function to handle user input and initiate translation
void getUserInput() {
    char input[MAX_INPUT_SIZE];
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter your English phrase (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        
        // Remove the newline character from input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator! Goodbye!\n");
            break;
        }

        char* translatedPhrase = translateToCat(input);
        printf("Cat Language: %s\n", translatedPhrase);
    }
}

// Main function
int main() {
    getUserInput();
    return 0;
}