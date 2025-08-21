//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// Function to translate a single character
char translate_char(char c) {
    switch (tolower(c)) {
        case 'a': return 'z';
        case 'b': return 'y';
        case 'c': return 'x';
        case 'd': return 'w';
        case 'e': return 'v';
        case 'f': return 'u';
        case 'g': return 't';
        case 'h': return 's';
        case 'i': return 'r';
        case 'j': return 'q';
        case 'k': return 'p';
        case 'l': return 'o';
        case 'm': return 'n';
        case 'n': return 'm';
        case 'o': return 'l';
        case 'p': return 'k';
        case 'q': return 'j';
        case 'r': return 'i';
        case 's': return 'h';
        case 't': return 'g';
        case 'u': return 'f';
        case 'v': return 'e';
        case 'w': return 'd';
        case 'x': return 'c';
        case 'y': return 'b';
        case 'z': return 'a';
        default: return c; // leave non-alphabetic characters unchanged
    }
}

// Function to translate a string to alien language
void translate_to_alien(char *input, char *output) {
    int i;
    for (i = 0; input[i] != '\0' && i < MAX_INPUT; i++) {
        output[i] = translate_char(input[i]);
    }
    output[i] = '\0'; // null-terminate the output string
}

// Main function
int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];

    printf("Welcome to the Zorgo Translator!\n");
    printf("Enter your English text (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye, Earthling!\n");
            break;
        }

        translate_to_alien(input, output);
        printf("In Zorgo: %s\n", output);
    }

    return 0;
}