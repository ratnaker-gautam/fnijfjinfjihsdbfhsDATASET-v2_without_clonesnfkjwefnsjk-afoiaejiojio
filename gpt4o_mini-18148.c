//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to translate a single word to the alien language
void translate_word(char *word, char *translated) {
    int len = strlen(word);
    int j = 0;

    // Process each character in the word
    for (int i = len - 1; i >= 0; i--) {
        char c = tolower(word[i]); // Reverse and convert to lower case for processing
        switch (c) {
            case 'a':
                translated[j++] = '@';
                break;
            case 'e':
                translated[j++] = '3';
                break;
            case 'i':
                translated[j++] = '!';
                break;
            case 'o':
                translated[j++] = '0';
                break;
            case 'u':
                translated[j++] = 'µ';
                break;
            default:
                translated[j++] = c;
                break;
        }
    }
    translated[j] = '\0'; // Null terminate the translated word
}

// Function to translate a sentence to the alien language
void translate_sentence(const char *sentence, char *translated) {
    char word[50];
    int pos = 0;

    // Split the sentence into words and translate each
    const char *ptr = sentence;
    while (sscanf(ptr, "%49s", word) == 1) {
        char translated_word[50];
        translate_word(word, translated_word);

        // Append the translated word to the translated sentence
        if (pos != 0) { // Add space before the word if not the first one
            translated[pos++] = ' ';
        }
        strcpy(&translated[pos], translated_word);
        pos += strlen(translated_word);
        
        // Move pointer forward in the original sentence
        ptr += strlen(word);
        while (*ptr && isspace(*ptr)) ptr++; // Skip spaces
    }
    translated[pos] = '\0'; // Null terminate the translated sentence
}

// Main function
int main() {
    char input[256];
    char translated[512];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a sentence in English (max 255 characters):\n");
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;

    // Translate the sentence
    translate_sentence(input, translated);

    // Output the translated sentence
    printf("Translated to Alien Language: %s\n", translated);

    return EXIT_SUCCESS;
}