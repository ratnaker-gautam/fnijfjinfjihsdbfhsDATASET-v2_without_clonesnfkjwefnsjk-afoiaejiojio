//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define ALIEN_VOCAB_SIZE 26

// Function prototypes
void translate_to_alien(const char *input, char *output);
char alien_letter(char letter);

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence to translate (max %d characters):\n", MAX_LENGTH - 1);
    
    // Read input from the user
    fgets(input, sizeof(input), stdin);
    // Remove the newline character if it exists
    input[strcspn(input, "\n")] = 0; 

    // Call translation function
    translate_to_alien(input, output);

    // Display the translated sentence
    printf("Translated Alien Sentence: %s\n", output);

    return 0;
}

// Function to translate each character to alien language
void translate_to_alien(const char *input, char *output) {
    int i = 0;

    while (input[i] != '\0') {
        // Convert each letter to alien language
        if (isalpha(input[i])) {
            output[i] = alien_letter(input[i]);
        } else {
            // Keep spaces and punctuation as is
            output[i] = input[i];
        }
        i++;
    }
    output[i] = '\0'; // Null terminate the output string
}

// Function to map English letters to some alien characters
char alien_letter(char letter) {
    if (islower(letter)) {
        return (letter - 'a' + 'z'); // Reverse 'a' to 'z', 'b' to 'y', etc.
    } else if (isupper(letter)) {
        return (letter - 'A' + 'Z'); // Reverse 'A' to 'Z', 'B' to 'Y', etc.
    }
    return letter; // Return unchanged for non-alphabet characters
}