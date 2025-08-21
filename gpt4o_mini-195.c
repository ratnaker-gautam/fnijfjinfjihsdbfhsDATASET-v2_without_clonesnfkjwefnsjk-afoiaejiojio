//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to translate English words to a basic Alien language
void translate_to_alien(const char *input, char *output) {
    size_t len = strlen(input);
    char alien_word[MAX_LENGTH];
    
    // Simple translation logic: swap vowels and append "z" at the end
    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        switch (input[i]) {
            case 'a':
                alien_word[j++] = 'x'; break;
            case 'e':
                alien_word[j++] = 'y'; break;
            case 'i':
                alien_word[j++] = 'z'; break;
            case 'o':
                alien_word[j++] = 'w'; break;
            case 'u':
                alien_word[j++] = 'v'; break;
            default:
                alien_word[j++] = input[i];
                break;
        }
    }
    
    // Append "z" to the end of the alien word
    alien_word[j++] = 'z';
    alien_word[j] = '\0';

    // Copy the alien word back to the output
    strcpy(output, alien_word);
}

// Function to handle user input and output translation
void start_translator() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("Enter a word to translate: ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        // Call the translation function
        translate_to_alien(input, output);
        printf("Alien translation: %s\n", output);
    }
}

int main() {
    start_translator();
    return 0;
}