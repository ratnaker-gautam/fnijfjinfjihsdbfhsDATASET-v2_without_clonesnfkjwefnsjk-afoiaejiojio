//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_TRANSLATIONS 50

// Function to translate a single word to Alien Language
void translate_to_alien(const char *word, char *alien_word) {
    int len = strlen(word);
    int j = 0;

    for (int i = 0; i < len; i++) {
        // Convert each alphabet character to lowercase
        char current_char = tolower(word[i]);

        // Translation logic for Alien Language
        if (current_char >= 'a' && current_char <= 'z') {
            // Example translation rules
            alien_word[j++] = (current_char - 'a' + 1) % 26 + 'a';  // Shift by 1
            alien_word[j++] = '-'; // Add a separator for each letter
        } else if (current_char == ' ') {
            alien_word[j++] = ' '; // Keep spaces as is
        } else {
            alien_word[j++] = current_char; // Keep any punctuation or symbols
        }
    }
    alien_word[j] = '\0'; // Null-terminate the string
}

// Function to print translated sentence
void print_translations(const char translations[MAX_TRANSLATIONS][MAX_WORD_LENGTH], int count) {
    printf("Alien Language Translations:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", translations[i]);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char alien_translation[MAX_WORD_LENGTH * 2]; // Allow for extra characters due to translation

    char translations[MAX_TRANSLATIONS][MAX_WORD_LENGTH];
    int translation_count = 0;

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter words to translate (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from fgets
        input[strcspn(input, "\n")] = '\0';

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        // Translate the input word(s)
        translate_to_alien(input, alien_translation);
        
        // Store in translations array if there is space
        if (translation_count < MAX_TRANSLATIONS) {
            strcpy(translations[translation_count], alien_translation);
            translation_count++;
        } else {
            printf("Translation limit reached! Cannot store more translations.\n");
        }

        // Print the translated word
        printf("Translated to Alien: %s\n", alien_translation);
    }

    // Print all translations at the end
    print_translations(translations, translation_count);

    printf("Thank you for using the Alien Language Translator! Goodbye!\n");
    return 0;
}