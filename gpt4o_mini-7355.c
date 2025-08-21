//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void welcomeMessage();
void translateToAlien(const char *input);
void printTranslation(const char *translated);
char convertCharToAlien(char ch);

int main() {
    welcomeMessage();
    
    char input[256];
    printf("Please enter a sentence to translate to Alien Language:\n");
    
    // Get input from user
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Translate the input to alien language
    translateToAlien(input);
    
    return 0;
}

void welcomeMessage() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("This program will translate your English sentences into a creative Alien language.\n");
    printf("Feel free to enter sentences of up to 255 characters.\n");
}

void translateToAlien(const char *input) {
    int length = strlen(input);
    char *translated = (char *)malloc(length + 1); // Allocate memory for translated string
    if (!translated) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    // Translate each character
    for (int i = 0; i < length; i++) {
        translated[i] = convertCharToAlien(input[i]);
    }
    translated[length] = '\0'; // Null-terminate the translated string

    printTranslation(translated);
    free(translated); // Free allocated memory
}

char convertCharToAlien(char ch) {
    // Simple translation logic: shift characters & replace with alien symbols
    if (ch >= 'a' && ch <= 'z') {
        return 'z' - (ch - 'a'); // Reverse the alphabet for small letters
    } else if (ch >= 'A' && ch <= 'Z') {
        return 'Z' - (ch - 'A'); // Reverse the alphabet for capital letters
    } else if (ch == ' ') {
        return '@'; // Space becomes '@'
    } else {
        return '*'; // Non-alphabet characters become '*'
    }
}

void printTranslation(const char *translated) {
    printf("Translated to Alien Language:\n");
    printf("%s\n", translated);
}