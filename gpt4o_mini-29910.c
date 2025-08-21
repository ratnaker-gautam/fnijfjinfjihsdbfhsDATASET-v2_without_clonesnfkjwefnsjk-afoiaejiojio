//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define ALIEN_LANGUAGE_SIZE 26

// Function to convert English character to Alien character
char to_alien_language(char ch) {
    // Mapping of ASCII A-Z to Alien A-Z (shifting by 3)
    if (ch >= 'A' && ch <= 'Z') {
        return 'A' + (ch - 'A' + 3) % ALIEN_LANGUAGE_SIZE;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 'a' + (ch - 'a' + 3) % ALIEN_LANGUAGE_SIZE;
    }
    return ch; // Non-alphabet characters are unchanged
}

// Function to convert a sentence into Alien Language
void convert_to_alien(const char *input, char *output) {
    int i = 0;
    while (input[i] != '\0' && i < MAX_LENGTH - 1) {
        output[i] = to_alien_language(input[i]);
        i++;
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Function to display the Alien Language
void display_title() {
    printf("================================\n");
    printf("  Alien Language Translator    \n");
    printf("================================\n");
}

// Main function demonstrating Alien language translation
int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    display_title();

    printf("Enter a sentence in English (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    convert_to_alien(input, output);

    printf("Original sentence: %s\n", input);
    printf("Translated to Alien Language: %s\n", output);

    // Personalization with feedback
    char feedback[MAX_LENGTH];
    printf("Please enter your alien name (max %d characters): ", MAX_LENGTH - 1);
    fgets(feedback, MAX_LENGTH, stdin);
    
    // Remove newline character if present
    len = strlen(feedback);
    if (len > 0 && feedback[len - 1] == '\n') {
        feedback[len - 1] = '\0';
    }

    printf("Thank you, %s! Your alien name shall be remembered.\n", feedback);
    printf("Translation operation completed successfully. Welcome to the alien realm!\n");

    return 0;
}