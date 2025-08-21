//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define ALIEN_LANG_LENGTH 26  // English alphabet a-z

// Function prototypes
void translate_to_alien_language(const char *input, char *output);
char to_alien_character(char c);

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a string to translate (max %d characters):\n", MAX_LEN - 1);
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        translate_to_alien_language(input, output);
        printf("Translated to Alien Language: %s\n", output);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}

void translate_to_alien_language(const char *input, char *output) {
    int i = 0;

    while (input[i] != '\0' && i < MAX_LEN - 1) {
        output[i] = to_alien_character(input[i]);
        i++;
    }
    output[i] = '\0';  // Null-terminate the output string
}

char to_alien_character(char c) {
    if (c >= 'a' && c <= 'z') {
        return 'z' - (c - 'a');  // Reverse the alphabet for alien language
    } else if (c >= 'A' && c <= 'Z') {
        return 'Z' - (c - 'A');  // Reverse the alphabet for alien language
    } else {
        return c;  // Keep non-alphabetic characters unchanged
    }
}

// Additional helper function to provide info about the translation
void display_translation_info() {
    printf("Alien Language Translation Rules:\n");
    printf("- Each letter is replaced by its reverse counterpart in the alphabet.\n");
    printf("- For example, 'a' becomes 'z', 'b' becomes 'y', etc.\n");
    printf("- Non-alphabet characters remain unchanged.\n");
}