//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_TRANSLATED 512

// Function to identify and translate words
void translate_to_cat_language(char *input, char *translated) {
    char *token;
    const char delimiters[] = " ,.!?";
    char *words[] = {
        "hello", "cat", "food", "friend", "play", "love", "quick", "sleep", "fun", "goodbye"
    };
    char *translations[] = {
        "meow", "meow-meow", "yum-yum", "purr-purr", "play-play", "purr", "zoom-zoom", "zzz", "yay", "bye-bye"
    };
    
    // Initialize the translated result with a cat-like greeting
    strcpy(translated, "Purrs and meows: ");
    
    // Tokenize the input string and translate
    token = strtok(input, delimiters);
    while (token != NULL) {
        // Convert to lowercase for comparison
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        
        // Check if the token matches any word to translate
        int found = 0;
        for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
            if (strcmp(token, words[i]) == 0) {
                strcat(translated, translations[i]);
                strcat(translated, " ");
                found = 1;
                break;
            }
        }
        
        // If no translation found, just append the original token
        if (!found) {
            strcat(translated, token);
            strcat(translated, " ");
        }
        
        // Get the next token
        token = strtok(NULL, delimiters);
    }
    
    // Add cat-like farewell
    strcat(translated, "Meow-meow!");
}

int main() {
    char input[MAX_INPUT];
    char translated[MAX_TRANSLATED];

    printf("Enter a sentence to be translated into Cat Language:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character if present
        input[strcspn(input, "\n")] = 0;
        
        // Translate
        translate_to_cat_language(input, translated);
        
        // Output the translated result
        printf("Translated: %s\n", translated);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    return 0;
}