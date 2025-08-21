//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Alien Language Translation function
void translateToAlien(char* input, char* output) {
    int i, j = 0;
    int length = strlen(input);

    for (i = 0; i < length; i++) {
        switch (input[i]) {
            case 'a': output[j++] = '1'; break;
            case 'b': output[j++] = '2'; break;
            case 'c': output[j++] = '3'; break;
            case 'd': output[j++] = '4'; break;
            case 'e': output[j++] = '5'; break;
            case 'f': output[j++] = '6'; break;
            case 'g': output[j++] = '7'; break;
            case 'h': output[j++] = '8'; break;
            case 'i': output[j++] = '9'; break;
            case 'j': output[j++] = '0'; break;
            case 'k': output[j++] = '!'; break;
            case 'l': output[j++] = '@'; break;
            case 'm': output[j++] = '#'; break;
            case 'n': output[j++] = '$'; break;
            case 'o': output[j++] = '%'; break;
            case 'p': output[j++] = '^'; break;
            case 'q': output[j++] = '&'; break;
            case 'r': output[j++] = '*'; break;
            case 's': output[j++] = '('; break;
            case 't': output[j++] = ')'; break;
            case 'u': output[j++] = '-'; break;
            case 'v': output[j++] = '+'; break;
            case 'w': output[j++] = '='; break;
            case 'x': output[j++] = '{'; break;
            case 'y': output[j++] = '}'; break;
            case 'z': output[j++] = '['; break;
            case ' ': output[j++] = '_'; break;
            default: output[j++] = input[i]; // copy any other char unchanged
        }
    }

    output[j] = '\0'; // Null-terminate the output string
}

// Function to handle user input and output
void alienTranslator() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter a message to translate (max %d characters):\n", MAX_LENGTH - 1);
    
    // Get user input
    if (fgets(input, MAX_LENGTH, stdin) != NULL) {
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Translate to Alien Language
        translateToAlien(input, output);

        // Display output
        printf("Your message in Alien Language is:\n%s\n", output);
    } else {
        printf("Error reading input. Please try again.\n");
    }
}

// Main function
int main() {
    alienTranslator();
    return 0;
}