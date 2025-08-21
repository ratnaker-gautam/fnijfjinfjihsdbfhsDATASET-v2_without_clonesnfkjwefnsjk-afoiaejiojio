//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: thoughtful
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 256

char translateChar(char c) {
    // Simple translation scheme
    char alienChars[] = "ᚠᚢᚦᚦᚨᚱᚴᚼᚾᛁᛇᛉᛋᛏᛒᛖᛗᛙᛦᛩ";
    if (c >= 'a' && c <= 'z') {
        return alienChars[c - 'a'];
    } else if (c >= 'A' && c <= 'Z') {
        return alienChars[c - 'A'];
    }
    return c; // Non-alphabetic characters remain unchanged
}

void translateToAlien(char *input, char *output) {
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        output[i] = translateChar(input[i]);
    }
    output[length] = '\0'; // Null terminate the output string
}

void displayInstructions() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("This translator converts your English text to a simple alien language.\n");
    printf("Type your text below (max length %d characters), and press Enter to translate.\n", MAX_LENGTH-1);
    printf("Press 'q' to quit at any time.\n\n");
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    displayInstructions();

    while (1) {
        printf("Enter your text: ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        // Check for quit condition
        if (strcmp(input, "q") == 0) {
            printf("Exiting translator. Goodbye!\n");
            break;
        }

        translateToAlien(input, output);
        printf("Translated text: %s\n\n", output);
    }
    
    return 0;
}