//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Function to translate English to Alien Language
void translateToAlien(char *input, char *output) {
    int i, j = 0;
    int length = strlen(input);
    
    for (i = 0; i < length; i++) {
        // Simple rules for translation! Let's have some fun!
        switch (input[i]) {
            case 'a':
                output[j++] = 'α'; // Replace 'a' with Alpha
                break;
            case 'e':
                output[j++] = 'ε'; // Replace 'e' with Epsilon
                break;
            case 'i':
                output[j++] = 'ι'; // Replace 'i' with Iota
                break;
            case 'o':
                output[j++] = 'ο'; // Replace 'o' with Omicron
                break;
            case 'u':
                output[j++] = 'υ'; // Replace 'u' with Upsilon
                break;
            case 'A':
                output[j++] = 'Λ'; // Replace 'A' with capital Lambda
                break;
            case 'E':
                output[j++] = 'Ε'; // Replace 'E' with capital Epsilon
                break;
            case 'I':
                output[j++] = 'Ι'; // Replace 'I' with capital Iota
                break;
            case 'O':
                output[j++] = 'Ω'; // Replace 'O' with capital Omega
                break;
            case 'U':
                output[j++] = 'Υ'; // Replace 'U' with capital Upsilon
                break;
            case ' ':
                output[j++] = ' '; // Spaces for clarity!
                break;
            default:
                output[j++] = input[i]; // Other characters remain unchanged!
                break;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to display the translated message
void displayTranslatedMessage(char *message) {
    printf("🚀 Translation in Alien Language: '%s' 🚀\n", message);
}

int main() {
    char input[MAX_LENGTH];    // Buffer for user input
    char output[MAX_LENGTH];   // Buffer for translated output

    printf("🌌 Welcome to the Alien Language Translator! 🌌\n");
    printf("Enter your message (max %d characters):\n", MAX_LENGTH - 1);
    
    // Input loop!
    while (fgets(input, sizeof(input), stdin)) {
        // Removing newline character, if present
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) {
            printf("👽 You have entered an empty message! Please try again. 👽\n");
            continue; // Ask for input again if input is empty!
        }

        translateToAlien(input, output); // Call to translation function!
        
        displayTranslatedMessage(output); // Display the translated message!
        
        // Prompting the user for another message
        printf("Enter another message (or press Ctrl+C to quit):\n");
    }

    printf("🛸 Thank you for using the Alien Language Translator! Until next time! 🛸\n");
    
    return 0; // Successful termination!
}