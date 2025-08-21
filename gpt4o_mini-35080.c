//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: lively
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 1000

// Define the alien character set (as an example)
char alienAlphabet[26] = {'!', '@', '#', '$', '%', '^', '&', '*', '(', ')', 
                          '-', '=', '+', '[', ']', '{', '}', ';', ':', 
                          '"', '<', '>', '?', '~', '`', '\\', '/'};

// Function to translate English text to Alien language
void translateToAlien(const char *input, char *output) {
    int i = 0, j = 0;
    
    while (input[i] != '\0') {
        if (input[i] >= 'a' && input[i] <= 'z') {
            output[j++] = alienAlphabet[input[i] - 'a'];
        } else if (input[i] >= 'A' && input[i] <= 'Z') {
            output[j++] = alienAlphabet[input[i] - 'A'];
        } else {
            // Keep spaces and punctuation unchanged
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';  // Null-terminate the output string
}

// Function to display the alien translation
void displayAlienTranslation(const char *translated) {
    printf("¡Alien Language Translation Complete! \n");
    printf("------------------------------------------------\n");
    printf("Translated Text: \n");
    printf("%s\n", translated);
    printf("------------------------------------------------\n");
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter the text in English (max %d characters):\n", MAX_LENGTH - 1);

    // Getting user input
    fgets(input, sizeof(input), stdin);
    
    // Removing newline character from the input if present
    input[strcspn(input, "\n")] = 0;

    // Translation to Alien language
    translateToAlien(input, output);

    // Display the result
    displayAlienTranslation(output);

    return 0;
}