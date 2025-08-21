//Code Llama-13B DATASET v1.0 Category: Alien Language Translator ; Style: surprised
// Alien Language Translator Program
#include <stdio.h>
#include <string.h>

// Function to translate from English to alien language
void translate_to_alien(char *input) {
    // Declare a buffer to hold the translated output
    char output[100];

    // Iterate through each character in the input string
    for (int i = 0; i < strlen(input); i++) {
        // Get the current character
        char c = input[i];

        // Translate the character based on the alien language rules
        if (c == 'a') {
            output[i] = 'A';
        } else if (c == 'e') {
            output[i] = 'E';
        } else if (c == 'i') {
            output[i] = 'I';
        } else if (c == 'o') {
            output[i] = 'O';
        } else if (c == 'u') {
            output[i] = 'U';
        } else {
            output[i] = c;
        }
    }

    // Print the translated output
    printf("%s\n", output);
}

// Function to translate from alien language to English
void translate_to_english(char *input) {
    // Declare a buffer to hold the translated output
    char output[100];

    // Iterate through each character in the input string
    for (int i = 0; i < strlen(input); i++) {
        // Get the current character
        char c = input[i];

        // Translate the character based on the English language rules
        if (c == 'A') {
            output[i] = 'a';
        } else if (c == 'E') {
            output[i] = 'e';
        } else if (c == 'I') {
            output[i] = 'i';
        } else if (c == 'O') {
            output[i] = 'o';
        } else if (c == 'U') {
            output[i] = 'u';
        } else {
            output[i] = c;
        }
    }

    // Print the translated output
    printf("%s\n", output);
}

int main() {
    // Declare a buffer to hold the input string
    char input[100];

    // Get the input string from the user
    printf("Enter a sentence in English: ");
    fgets(input, 100, stdin);

    // Translate the input string to alien language
    translate_to_alien(input);

    // Translate the input string from alien language to English
    translate_to_english(input);

    return 0;
}