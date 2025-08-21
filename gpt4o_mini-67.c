//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define ALIEN_DICTIONARY_SIZE 26

// Alien letter mapping for the translator (A-Z -> 1-26)
const char *alien_dictionary[ALIEN_DICTIONARY_SIZE] = {
    "ZIL", "ARF", "GLO", "NEK", "SQU", "KWI", "BOG", "RIG", "PAX", 
    "VUT", "JEE", "XIN", "HAK", "LER", "QOP", "BAS", "MIK", "NEX",
    "ZUA", "TEL", "SOM", "YASP", "QUO", "JIB", "REX", "DOP", 
};

// Function to translate character to alien language
const char* translate_char_to_alien(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return alien_dictionary[ch - 'A'];
    } else if (ch >= 'a' && ch <= 'z') {
        return alien_dictionary[ch - 'a'];
    }
    return ""; // Return empty string for non-alphabet characters
}

// Function to translate a given string to alien
void translate_to_alien(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string

    // Loop through each character in the input
    for (int i = 0; input[i] != '\0'; i++) {
        const char *alien_word = translate_char_to_alien(input[i]);
        strcat(output, alien_word);
        strcat(output, " "); // Add space between alien words
    }
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    char output[1024]; // Sufficient space for translation

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter your text (only alphabets, max %d characters):\n", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Translate input to alien language
    translate_to_alien(input, output);

    // Display the translated alien language text
    printf("Translated to Alien Language:\n%s\n", output);

    return 0;
}