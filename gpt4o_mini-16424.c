//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert a character to its alien language equivalent
char alien_language_converter(char ch) {
    // Simple inversion of letters
    if (isalpha(ch)) {
        if (isupper(ch)) {
            return 'Z' - (ch - 'A'); // Inverts A-Z
        }
        if (islower(ch)) {
            return 'z' - (ch - 'a'); // Inverts a-z
        }
    } 
    return ch; // Return unchanged if not a letter
}

// Function to convert a string to an alien language phrase
void convert_to_alien_language(const char *input, char *output) {
    while (*input) {
        *output = alien_language_converter(*input);
        input++;
        output++;
    }
    *output = '\0'; // Null terminate the output string
}

// Function to read user input from terminal safely
void safe_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove trailing newline
    }
}

// Function to display the converted alien language phrase
void display_converted_phrase(const char *original, const char *converted) {
    printf("Original Phrase: %s\n", original);
    printf("Alien Language Translation: %s\n", converted);
}

// Main program function
int main() {
    const size_t BUFFER_SIZE = 100;
    char input[BUFFER_SIZE];
    char converted[BUFFER_SIZE];

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Please enter a phrase to translate into alien language:\n");

    safe_input(input, BUFFER_SIZE); // Read user input

    convert_to_alien_language(input, converted); // Convert input to alien language

    display_converted_phrase(input, converted); // Display the original and converted phrases

    return 0;
}