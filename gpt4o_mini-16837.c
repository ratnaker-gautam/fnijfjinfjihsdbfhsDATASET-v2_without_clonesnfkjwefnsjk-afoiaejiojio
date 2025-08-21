//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Function to translate English text to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    int i, j = 0;

    for (i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case 'a':
            case 'A':
                strcpy(&output[j], "miau");
                j += strlen("miau");
                break;
            case 'e':
            case 'E':
                strcpy(&output[j], "purr");
                j += strlen("purr");
                break;
            case 'i':
            case 'I':
                strcpy(&output[j], "hiss");
                j += strlen("hiss");
                break;
            case 'o':
            case 'O':
                strcpy(&output[j], "meow");
                j += strlen("meow");
                break;
            case 'u':
            case 'U':
                strcpy(&output[j], "purrr");
                j += strlen("purrr");
                break;
            default:
                output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to print the translated text
void printTranslatedText(const char *translatedText) {
    printf("Translated Cat Language: %s\n", translatedText);
}

int main() {
    char inputText[MAX_LENGTH];
    char translatedText[MAX_LENGTH * 5]; // Allocate more space to accommodate expanded texts due to translations

    printf("Welcome to Cat Language Translator!\n");
    printf("Please enter a sentence to translate (max %d characters):\n", MAX_LENGTH - 1);

    // Read user input
    if (fgets(inputText, MAX_LENGTH, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(inputText);
        if (len > 0 && inputText[len - 1] == '\n') {
            inputText[len - 1] = '\0';
        }

        // Translate the input text to Cat Language
        translateToCatLanguage(inputText, translatedText);

        // Print the translated text
        printTranslatedText(translatedText);
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}