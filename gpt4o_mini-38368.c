//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to translate English to Alien Language
void translateToAlien(char* input, char* output) {
    // Mapping of English letters to Alien letters
    char *english = "abcdefghijklmnopqrstuvwxyz";
    char *alien = "zxywvutsrqponmlkjihgfedcba";

    // Convert each character in input to Alien language
    for (int i = 0; i < strlen(input); i++) {
        char ch = tolower(input[i]);

        // Check if character is a letter
        if (isalpha(ch)) {
            // Find the index in the english array
            char *pos = strchr(english, ch);
            int index = pos - english;  // Calculate index

            // Replace with corresponding alien character
            output[i] = alien[index];
        } else {
            // For non-alphabet characters, keep them as is
            output[i] = input[i];
        }
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type a message in English (max %d characters):\n", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character if present
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    // Translate to Alien
    translateToAlien(input, output);

    // Display the translation
    printf("Your message in Alien Language:\n");
    printf("%s\n", output);

    // Artistic ending signatures
    printf("\n***********************\n");
    printf("Translated with care by the Intergalactic Linguists!\n");
    printf("Stay curious and keep exploring! 🌌\n");
    printf("***********************\n");

    return 0;
}