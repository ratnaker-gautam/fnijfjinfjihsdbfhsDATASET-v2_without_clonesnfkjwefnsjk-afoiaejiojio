//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void translateToAlien(char *input, char *output);
void convertVowels(char *str);
void appendAlienSuffix(char *str, char *suffix);

int main() {
    char input[MAX_LENGTH], output[MAX_LENGTH];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English (max %d characters):\n", MAX_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';
    
    translateToAlien(input, output);
    
    printf("Translated sentence in Alien Language: \n%s\n", output);
    
    return 0;
}

// Function to translate an English sentence to Alien Language
void translateToAlien(char *input, char *output) {
    char suffix[] = "zorb";
    convertVowels(input);
    appendAlienSuffix(input, suffix);
    strcpy(output, input);
}

// Function to replace vowels with corresponding alien characters
void convertVowels(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        switch (tolower(str[i])) {
            case 'a': str[i] = '4'; break; // Replace 'a' with '4'
            case 'e': str[i] = '3'; break; // Replace 'e' with '3'
            case 'i': str[i] = '1'; break; // Replace 'i' with '1'
            case 'o': str[i] = '0'; break; // Replace 'o' with '0'
            case 'u': str[i] = 'u'; break; // Leave 'u' as is
        }
    }
}

// Function to append a given alien suffix to the input string
void appendAlienSuffix(char *str, char *suffix) {
    int strLength = strlen(str);
    int suffixLength = strlen(suffix);
    
    if (strLength + suffixLength < MAX_LENGTH) {
        strcat(str, suffix);
    } else {
        printf("Warning: Resulting translation exceeds maximum length!\n");
        strncpy(str + (MAX_LENGTH - suffixLength - 1), suffix, suffixLength);
        str[MAX_LENGTH - 1] = '\0'; // Ensure null termination
    }
}