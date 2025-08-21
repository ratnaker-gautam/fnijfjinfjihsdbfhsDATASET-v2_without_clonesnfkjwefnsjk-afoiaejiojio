//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: systematic
#include <stdio.h>
#include <string.h>

#define MAX_LEN 256

// Function prototypes.
void translateToAlien(char *input, char *output);
void printTranslation(char *translated);

int main() {
    char input[MAX_LEN];
    char translated[MAX_LEN];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (max %d characters):\n", MAX_LEN - 1);
    
    // Get input from the user
    fgets(input, MAX_LEN, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0; 

    // Translate input to alien language
    translateToAlien(input, translated);

    // Print the translated sentence
    printTranslation(translated);

    return 0;
}

// Function to translate English to alien language
void translateToAlien(char *input, char *output) {
    // Define a simple character mapping for translation
    char english[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ ";
    char alien[] = "zxywvutsrqponmlkjihgfedcbaZYXWVUTSRQPONMLKJIHGFEDCBA@";
    
    size_t inputLength = strlen(input);
    for (size_t i = 0; i < inputLength; ++i) {
        char *pos = strchr(english, input[i]);
        if (pos) {
            // Find the corresponding alien character
            size_t index = pos - english; // Distance from the beginning of the string
            output[i] = alien[index];
        } else {
            // If character not found, keep it unchanged (punctuation, etc.)
            output[i] = input[i];
        }
    }
    output[inputLength] = '\0'; // Null-terminate the output string
}

// Function to print the translated sentence
void printTranslation(char *translated) {
    printf("Translated sentence in Alien Language:\n");
    printf("%s\n", translated);
}