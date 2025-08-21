//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define ALIEN_LANG_SIZE 26
#define ALPHABET "abcdefghijklmnopqrstuvwxyz"

// Function prototypes
void initialize_translation_map(char translation_map[]);
char translate_character(char ch, char translation_map[]);
void translate_sentence(char *input, char *output, char translation_map[]);

int main() {
    // Initialize the translation map
    char translation_map[ALIEN_LANG_SIZE];
    initialize_translation_map(translation_map);

    char input[MAX_INPUT];
    char output[MAX_INPUT];

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter a sentence to translate into the alien language:\n");
    
    // Get user input
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove the newline character

    // Translate the sentence
    translate_sentence(input, output, translation_map);
    
    printf("Translated Sentence: %s\n", output);
    return 0;
}

// Function to initialize the translation mapping
void initialize_translation_map(char translation_map[]) {
    // Create a simple mapping for translation
    for (int i = 0; i < ALIEN_LANG_SIZE; i++) {
        translation_map[i] = ALPHABET[(i + 3) % ALIEN_LANG_SIZE]; // Shift letters by 3 positions
    }
}

// Function to translate a single character
char translate_character(char ch, char translation_map[]) {
    if (ch >= 'a' && ch <= 'z') {
        return translation_map[ch - 'a'];
    }
    return ch; // Return character unchanged if not a lowercase letter
}

// Function to translate the entire sentence
void translate_sentence(char *input, char *output, char translation_map[]) {
    int i = 0, j = 0;
    while (input[i] != '\0' && j < MAX_INPUT - 1) {
        output[j++] = translate_character(input[i], translation_map);
        i++;
    }
    output[j] = '\0'; // Null-terminate the output string
}