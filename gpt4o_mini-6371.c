//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function declarations
void displayMenu();
void translateToAlien(char* input);
void appendTranslation(char* output, const char* addStr);
char* toUpperCase(char* str);
void clearInputBuffer();

// Alien language translation mappings
const char* englishToAlienMap[][2] = {
    {"a", "zq"}, {"b", "py"}, {"c", "rw"}, {"d", "sx"},
    {"e", "ct"}, {"f", "nl"}, {"g", "vn"}, {"h", "bm"},
    {"i", "hs"}, {"j", "tr"}, {"k", "oj"}, {"l", "qx"},
    {"m", "fs"}, {"n", "kg"}, {"o", "jv"}, {"p", "wu"},
    {"q", "me"}, {"r", "pb"}, {"s", "et"}, {"t", "lz"},
    {"u", "xy"}, {"v", "zd"}, {"w", "ac"}, {"x", "fn"},
    {"y", "jh"}, {"z", "iq"}, {" ", " "}
};

#define MAX_INPUT_LENGTH 256
#define ALIEN_WORD_LENGTH 100

int main() {
    char input[MAX_INPUT_LENGTH];
    
    while (1) {
        displayMenu();

        // Get user input
        printf("Enter text to translate (or 'exit' to quit): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        clearInputBuffer();

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting translator. Goodbye!\n");
            break;
        }

        // Translate input to alien language
        translateToAlien(input);
    }
    
    return 0;
}

void displayMenu() {
    printf("=== Alien Language Translator ===\n");
    printf("1. Translate English to Alien Language\n");
    printf("2. Exit\n");
}

void translateToAlien(char* input) {
    char output[ALIEN_WORD_LENGTH] = "";
    char upperInput[MAX_INPUT_LENGTH];

    // Convert the input to uppercase for consistent translations
    strcpy(upperInput, toUpperCase(input));

    // Translate each character in the input
    for (int i = 0; i < strlen(upperInput); i++) {
        char inputChar[2] = {upperInput[i], '\0'};
        int found = 0;

        // Look for the character in the translation map
        for (int j = 0; j < (sizeof(englishToAlienMap) / sizeof(englishToAlienMap[0])); j++) {
            if (strcmp(inputChar, englishToAlienMap[j][0]) == 0) {
                appendTranslation(output, englishToAlienMap[j][1]);
                found = 1;
                break;
            }
        }
        // If character not found, append a question mark
        if (!found) {
            appendTranslation(output, "?");
        }
    }

    printf("Translated to Alien Language: %s\n\n", output);
}

void appendTranslation(char* output, const char* addStr) {
    strcat(output, addStr);
}

char* toUpperCase(char* str) {
    static char upperStr[MAX_INPUT_LENGTH];
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        upperStr[i] = (str[i] >= 'a' && str[i] <= 'z') ? str[i] - 32 : str[i];
    }
    upperStr[i] = '\0';
    return upperStr;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}