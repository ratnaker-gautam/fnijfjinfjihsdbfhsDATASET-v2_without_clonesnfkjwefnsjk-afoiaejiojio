//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 256

// Alien language character mappings
char translate_char(char ch) {
    switch(tolower(ch)) {
        case 'a': return '@';
        case 'e': return '3';
        case 'i': return '!';
        case 'o': return '0';
        case 'u': return '#';
        case 'b': return '8';
        case 'c': return '<';
        case 'd': return 'D';
        case 'f': return 'F';
        case 'g': return '9';
        case 'h': return '#';
        case 'j': return '>';
        case 'k': return '&';
        case 'l': return '1';
        case 'm': return 'M';
        case 'n': return 'N';
        case 'p': return 'P';
        case 'q': return '?';
        case 'r': return 'R';
        case 's': return '5';
        case 't': return '7';
        case 'v': return '^';
        case 'w': return 'W';
        case 'x': return 'X';
        case 'y': return 'Y';
        case 'z': return 'Z';
        default : return ch; // Non-alphabetical characters remain the same
    }
}

void translate_to_alien(const char *input, char *output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0' && j < MAX_LEN - 1; i++) {
        output[j++] = translate_char(input[i]);
    }
    output[j] = '\0'; // Null terminate the output string
}

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (max %d characters):\n", MAX_LEN - 1);
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        translate_to_alien(input, output);
        printf("Translated to Alien Language: %s\n", output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}