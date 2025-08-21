//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to convert a character to Cat Language
char toCatChar(char c) {
    // Make vowel characters into their Cat sounds
    switch(tolower(c)) {
        case 'a': return 'm'; // 'meow'
        case 'e': return 'p'; // 'purr'
        case 'i': return 'h'; // 'hiss'
        case 'o': return 'r'; // 'roar'
        case 'u': return 't'; // 'twitch'
        default:  return c;   // Leave consonants as they are
    }
}

// Function to translate a human sentence to Cat Language
void translateToCatLanguage(char *input, char *output) {
    int i = 0, j = 0;
    while (input[i] != '\0' && j < MAX_LENGTH - 1) {
        if (isalpha(input[i])) {
            char translatedChar = toCatChar(input[i]);
            output[j++] = translatedChar;
        } else {
            output[j++] = input[i]; // Copy non-alphabet characters directly
        }
        i++;
    }
    output[j] = '\0'; // Null terminate the output string
}

// Main function to drive the translator program
int main() {
    char humanInput[MAX_LENGTH];
    char catOutput[MAX_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence (max %d characters):\n", MAX_LENGTH - 1);
    fgets(humanInput, MAX_LENGTH, stdin);

    // Removing newline character from input if present
    size_t len = strlen(humanInput);
    if (len > 0 && humanInput[len - 1] == '\n') {
        humanInput[len - 1] = '\0';
    }

    // Translate the input to Cat Language
    translateToCatLanguage(humanInput, catOutput);

    printf("Your sentence in Cat Language is:\n");
    printf("%s\n", catOutput);
    
    printf("May your day be as delightful as a cat's nap!\n");
    return 0;
}