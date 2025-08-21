//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// A mapping of human letters to an alien language
char* translate_char_to_alien(char c) {
    switch(c) {
        case 'a': return "🛸";
        case 'b': return "🐲";
        case 'c': return "🌌";
        case 'd': return "✨";
        case 'e': return "🌟";
        case 'f': return "🚀";
        case 'g': return "🌙";
        case 'h': return "🌈";
        case 'i': return "🎆";
        case 'j': return "⚡";
        case 'k': return "💫";
        case 'l': return "🦄";
        case 'm': return "🌿";
        case 'n': return "🍂";
        case 'o': return "🛰";
        case 'p': return "🌠";
        case 'q': return "🛸";
        case 'r': return "🚲";
        case 's': return "🐉";
        case 't': return "🌍";
        case 'u': return "🌊";
        case 'v': return "🌪️";
        case 'w': return "🌷";
        case 'x': return "🦋";
        case 'y': return "🧚";
        case 'z': return "👽";
        default: return NULL; // Non-mappable characters
    }
}

void convert_to_alien_language(const char *input, char *output) {
    int output_index = 0;
    for (int i = 0; i < strlen(input); i++) {
        char *alien_char = translate_char_to_alien(input[i]);
        if (alien_char != NULL) {
            // Copy alien symbol to output
            strcpy(&output[output_index], alien_char);
            output_index += strlen(alien_char);
        } else {
            // Preserve the original character if no translation is found
            output[output_index++] = input[i];
        }
    }
    output[output_index] = '\0'; // Null terminate the output string
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 3]; // Output size (max possible) should accommodate larger alien symbols
    
    printf("Enter a string in human language to translate to alien language:\n");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character at the end if exists
    input[strcspn(input, "\n")] = 0;

    convert_to_alien_language(input, output);
    
    printf("Translated to Alien Language: %s\n", output);
    return 0;
}