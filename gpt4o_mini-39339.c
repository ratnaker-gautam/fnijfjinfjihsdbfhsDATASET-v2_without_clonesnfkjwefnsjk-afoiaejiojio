//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256
#define ALIEN_LAN_LEN 128

// Alien language character mapping
const char alienMap[26] = {
    'z', 'y', 'x', 'w', 'v', 'u', 't', 's', 'r', 
    'q', 'p', 'o', 'n', 'm', 'l', 'k', 'j', 'i', 
    'h', 'g', 'f', 'e', 'd', 'c', 'b', 'a'
};

// Function to convert a character to its alien equivalent
char toAlien(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return alienMap[ch - 'a'];
    }
    else if (ch >= 'A' && ch <= 'Z') {
        return alienMap[ch - 'A'] - 'a' + 'A'; // Preserve upper case
    }
    return ch; // Non-alphabetic characters remain the same
}

// Function to translate a string to alien language
void translateToAlien(const char *input, char *output) {
    while (*input) {
        *output++ = toAlien(*input++);
    }
    *output = '\0'; // Null terminate the output string
}

// Function to display the translation
void displayTranslation(const char *original, const char *translation) {
    printf("Original: %s\n", original);
    printf("Alien: %s\n\n", translation);
}

// Main function where the magic happens
int main() {
    char input[MAX_LEN];
    char translation[ALIEN_LAN_LEN];

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Type your message (max %d characters) and hit ENTER:\n", MAX_LEN - 1);
    
    while (fgets(input, sizeof(input), stdin)) {
        // Strip newline character from input
        input[strcspn(input, "\n")] = '\0';
        
        if (strlen(input) == 0) {
            printf("Exiting translator...\n");
            break;
        }

        // Translate the input to alien language
        translateToAlien(input, translation);
        
        // Display the original and translated message
        displayTranslation(input, translation);
        
        printf("Type another message (or just press ENTER to exit):\n");
    }
    
    return 0;
}