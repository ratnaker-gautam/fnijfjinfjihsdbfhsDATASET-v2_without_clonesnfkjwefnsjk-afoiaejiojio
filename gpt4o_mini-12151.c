//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining maximum lengths for cat language
#define MAX_LEN 256
#define CAT_WORD_LENGTH 5

// Function to convert English to Cat Language
void convertToCatLang(const char *input, char *output) {
    int len = strlen(input);
    // Initial index for output
    int outIndex = 0;

    // Iterate through each character of the input
    for (int i = 0; i < len; i++) {
        switch (input[i]) {
            case 'a':
            case 'A':
                strcpy(&output[outIndex], "meow"); 
                outIndex += strlen("meow");
                break;
            case 'e':
            case 'E':
                strcpy(&output[outIndex], "purr"); 
                outIndex += strlen("purr");
                break;
            case 'i':
            case 'I':
                strcpy(&output[outIndex], "hiss"); 
                outIndex += strlen("hiss");
                break;
            case 'o':
            case 'O':
                strcpy(&output[outIndex], "mew"); 
                outIndex += strlen("mew");
                break;
            case 'u':
            case 'U':
                strcpy(&output[outIndex], "purrr"); 
                outIndex += strlen("purrr");
                break;
            default:
                // Copying the character as is if not a vowel
                output[outIndex++] = input[i];
                break;
        }
    }
    output[outIndex] = '\0'; // Null-terminate the output string
}

// Function to display the translation
void displayTranslation(const char *original, const char *translated) {
    printf("Original text: \"%s\"\n", original);
    printf("Cat Language: \"%s\"\n", translated);
}

// Main function to run the program
int main() {
    char input[MAX_LEN];
    char output[MAX_LEN * CAT_WORD_LENGTH]; // Cat language output

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter your text (max %d characters): ", MAX_LEN - 1);
    fgets(input, sizeof(input), stdin);
    
    // Removing newline character from the input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Convert to Cat Language
    convertToCatLang(input, output);
    
    // Display the translation
    displayTranslation(input, output);

    return 0;
}