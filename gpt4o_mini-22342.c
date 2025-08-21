//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define ALIEN_WORD_COUNT 5

// Define the alien language vocabulary
const char *englishWords[ALIEN_WORD_COUNT] = {
    "hello", "world", "alien", "code", "translate"
};

const char *alienWords[ALIEN_WORD_COUNT] = {
    "grree", "vlaa", "xorm", "nark", "zzrill"
};

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to translate the input phrase to alien language
void translateToAlien(char *input) {
    char *token = strtok(input, " ");
    printf("Translating to Alien Language:\n");

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < ALIEN_WORD_COUNT; i++) {
            if (strcmp(token, englishWords[i]) == 0) {
                printf("%s ", alienWords[i]);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // Leave untranslated words as is
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to get input from the user
void getInput(char *input) {
    printf("Please enter a phrase in English to translate (max %d characters):\n", MAX_INPUT_SIZE);
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline
}

int main() {
    char input[MAX_INPUT_SIZE];
    printf("🚀 Welcome to the Alien Language Translator! 🌌\n");
    
    getInput(input); // Get input from the user
    toLowerCase(input); // Convert input to lowercase
    translateToAlien(input); // Translate the input
    
    printf("🪐 Translation complete! Speak like an alien today! 👽\n");
    
    return 0;
}