//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to translate English to Cat Language
void toCatLanguage(const char* input, char* output) {
    int len = strlen(input);
    int j = 0;

    for (int i = 0; i < len; i++) {
        char ch = input[i];

        // Handle spaces
        if (isspace(ch)) {
            output[j++] = ' ';
            continue;
        }

        // Convert normal characters into Cat Language by appending "meow"
        output[j++] = ch;
        output[j++] = 'm';
        output[j++] = 'e';
        output[j++] = 'o';
        output[j++] = 'w';
    }
    output[j] = '\0'; // Null-terminating the output string
}

// Function to print instructions
void printInstructions() {
    printf("Welcome to Cat Language Translator!\n");
    printf("Enter a sentence in English and see it transformed into Cat Language.\n");
    printf("Type 'exit' to quit the program.\n");
}

// Main function
int main() {
    char input[256];
    char output[1024]; // Output can be larger due to added "meow"
    
    printInstructions();
    
    while (1) {
        printf("Enter your text: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        // Check for exit command
        if (strcmp(input, "exit") == 0){
            printf("Goodbye!\n");
            break;
        }

        // Translate to Cat Language
        toCatLanguage(input, output);
        
        // Print the translated text
        printf("In Cat Language: %s\n", output);
    }

    return 0;
}