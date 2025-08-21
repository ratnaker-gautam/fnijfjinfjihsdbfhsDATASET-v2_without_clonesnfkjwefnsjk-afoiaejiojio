//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_LENGTH 100
#define ALIEN_LANG "zqxw"

char* translateToAlien(char* word) {
    static char translated[MAX_LENGTH];
    int len = strlen(word);
    int j = 0;

    for (int i = 0; i < len; i++) {
        // Simple translation: a=1, b=2, ..., z=26 mapped to alien language
        if (word[i] >= 'a' && word[i] <= 'z') {
            translated[j++] = ALIEN_LANG[(word[i] - 'a') % strlen(ALIEN_LANG)];
        } else if (word[i] >= 'A' && word[i] <= 'Z') {
            translated[j++] = ALIEN_LANG[(word[i] - 'A') % strlen(ALIEN_LANG)];
        } else {
            translated[j++] = word[i]; // Keep the character unchanged if not a letter
        }
    }
    translated[j] = '\0'; // Null-terminate the translated string
    return translated;
}

int main() {
    char input[MAX_LENGTH];
    char choice;

    printf("=== Alien Language Translator ===\n");
    printf("Translate your English words to Alien language!\n");

    do {
        printf("Enter a word or phrase (max %d characters): ", MAX_LENGTH - 1);
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        printf("Translated to Alien: %s\n", translateToAlien(input));

        printf("Do you want to translate another word (y/n)? ");
        choice = getchar(); // Read the next character
        while (getchar() != '\n'); // Clear the input buffer
    } while (choice == 'y' || choice == 'Y');
    
    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}