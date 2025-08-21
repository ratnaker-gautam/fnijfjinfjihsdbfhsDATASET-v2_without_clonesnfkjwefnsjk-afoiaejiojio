//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototype
void translate_to_alien_language(const char *input, char *output);

// Define constants for alien language translation
#define MAX_LENGTH 256

// A simple mapping of letters to alien symbols
char get_alien_char(char ch) {
    switch(ch) {
        case 'a': return '@';
        case 'b': return '8';
        case 'c': return '!';
        case 'd': return '$';
        case 'e': return '3';
        case 'f': return '#';
        case 'g': return '%';
        case 'h': return '^';
        case 'i': return '&';
        case 'j': return '*';
        case 'k': return '(';
        case 'l': return ')';
        case 'm': return '-';
        case 'n': return '_';
        case 'o': return '+';
        case 'p': return '=';
        case 'q': return '{';
        case 'r': return '}';
        case 's': return ':';
        case 't': return ';';
        case 'u': return '<';
        case 'v': return '>';
        case 'w': return '?';
        case 'x': return '[';
        case 'y': return ']';
        case 'z': return '~';
        case 'A': return '1';
        case 'B': return '2';
        case 'C': return '4';
        case 'D': return '5';
        case 'E': return '6';
        case 'F': return '7';
        case 'G': return '9';
        case 'H': return '0';
        case 'I': return '|';
        case 'J': return '\\';
        case 'K': return '/';
        case 'L': return '`';
        case 'M': return '\"';
        case 'N': return '\'';
        case 'O': return '>';
        case 'P': return '<';
        default: return ch; // Default to the same character if not found
    }
}

// Function to translate English text to Alien Language
void translate_to_alien_language(const char *input, char *output) {
    size_t i, j = 0;
    for (i = 0; input[i] != '\0' && j < MAX_LENGTH - 1; i++) {
        output[j++] = get_alien_char(input[i]);
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter text to translate (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        translate_to_alien_language(input, output);
        printf("Translated to Alien Language: %s\n", output);
    }

    printf("Thank you for using the Alien Language Translator. Goodbye!\n");
    
    return 0;
}