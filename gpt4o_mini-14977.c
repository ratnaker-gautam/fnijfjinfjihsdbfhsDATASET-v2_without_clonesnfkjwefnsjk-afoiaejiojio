//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define alien terms for English alphabet
const char* alienLanguage[] = {
    "Zor", "Blip", "Snak", "Flar", "Glip", "Yarn",
    "Korp", "Lavu", "Nux", "Wibb", "Qazz", "Jook",
    "Fuzz", "Trep", "Harn", "Zazz", "Xel", "Gon",
    "Dree", "Slog", "Pik", "Vorn", "Shree", "Zent",
    "Terg", "Ploo", "Nurf", "Bizz", "Clap", "Freen",
    "Mox", "Smut", "Quik", "Wurf", "Dizz", "Lang"
};

// Function to convert English characters to alien terms
void translateToAlien(const char* input, char* output) {
    int len = strlen(input);
    
    for(int i = 0; i < len; i++) {
        if(input[i] >= 'a' && input[i] <= 'z') {
            strcat(output, alienLanguage[input[i] - 'a']);
        } else if(input[i] >= 'A' && input[i] <= 'Z') {
            strcat(output, alienLanguage[input[i] - 'A']);
        } else {
            strcat(output, " ");  // For spaces and non-alphabetic characters
        }
    }
}

// Helper function to clear output buffer
void clearOutput(char* output) {
    for(int i = 0; i < strlen(output); i++) {
        output[i] = '\0';
    }
}

// Main function
int main() {
    char inputBuffer[256];
    char outputBuffer[1024] = "";  

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter a phrase in English (max 255 characters):\n");

    if(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        // Remove newline character if present
        inputBuffer[strcspn(inputBuffer, "\n")] = 0;

        // Translate the input to alien language
        translateToAlien(inputBuffer, outputBuffer);

        // Print the resulting alien phrase
        printf("Translated to Alien Language: %s\n", outputBuffer);
    }

    // Clear the output buffer before reuse
    clearOutput(outputBuffer);

    return 0;
}