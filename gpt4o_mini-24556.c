//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

void translateToCatLanguage(char *input, char *output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0'; i++) {
        // Check if the character is a vowel
        char ch = tolower(input[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            // Append "meow" and the vowel to the output
            output[j++] = 'm';
            output[j++] = 'e';
            output[j++] = 'o';
            output[j++] = 'w';
            output[j++] = ch; // the vowel
        } else {
            // Append the original character
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the translated string
}

int main() {
    char input[MAX_SIZE];
    char output[MAX_SIZE];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a phrase in English (max %d characters, type 'exit' to quit):\n", MAX_SIZE - 1);
    
    while (1) {
        printf("> ");
        fgets(input, MAX_SIZE, stdin);
        
        // Remove the newline character from the string
        input[strcspn(input, "\n")] = 0; 
        
        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Meow!\n");
            break;
        }

        // Translate to Cat Language
        translateToCatLanguage(input, output);
        
        printf("Translated to Cat Language:\n");
        printf("%s\n", output);
    }

    return 0;
}