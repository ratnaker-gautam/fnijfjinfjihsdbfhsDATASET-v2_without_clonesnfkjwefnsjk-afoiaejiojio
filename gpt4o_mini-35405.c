//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// Function declaration
void displayInstructions();
void translateToCatLanguage(const char *input, char *output);
char *toCatSound(char c);
void inputLoop();

int main() {
    displayInstructions();  // Show the user how to use the program
    inputLoop();  // Start the interactive input loop
    return 0;
}

void displayInstructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a sentence to see it translated into Cat Language.\n");
    printf("Type 'exit' to quit the program.\n\n");
}

void inputLoop() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 3];  // More space for output considering translations
    
    while (1) {
        printf("Enter a sentence: ");
        fgets(input, MAX_LENGTH, stdin);  // Get user input
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        
        if (strcmp(input, "exit") == 0) {  
            printf("Exiting the Cat Language Translator. Goodbye!\n");
            break;  // Exit if the user types "exit"
        }

        translateToCatLanguage(input, output);
        printf("Translated to Cat Language: %s\n\n", output);
    }
}

void translateToCatLanguage(const char *input, char *output) {
    output[0] = '\0';  // Clear the output string

    for (int i = 0; input[i] != '\0'; i++) {
        char *catSound = toCatSound(input[i]);
        strcat(output, catSound);  // Append the cat sound to output
    }
}

char *toCatSound(char c) {
    static char sound[4];
    
    if (c >= 'A' && c <= 'Z') {
        c = c + 32;  // Convert to lowercase for uniformity
    }

    switch (c) {
        case 'a':
            return "mew";  // Cat sound for 'a'
        case 'b':
            return "meow";
        case 'c':
            return "purr";
        case 'd':
            return "hiss";
        case 'e':
            return "mewmew";
        case 'f':
            return "yowl";
        case 'g':
            return "meow";
        case 'h':
            return "hiss";
        case 'i':
            return "purr";
        case 'j':
            return "mew";
        case 'k':
            return "hiss";
        case 'l':
            return "purr";
        case 'm':
            return "meow";
        case 'n':
            return "mew";
        case 'o':
            return "purr";
        case 'p':
            return "meow";
        case 'q':
            return "hiss";
        case 'r':
            return "mew";
        case 's':
            return "mewmew";
        case 't':
            return "meow";
        case 'u':
            return "purr";  
        case 'v':
            return "yowl";
        case 'w':
            return "mew";
        case 'x':
            return "purr";
        case 'y':
            return "meow";
        case 'z':
            return "hiss";
        case ' ':
            return " ";  // Space remains a space
        default:
            return " ";  // Any unsupported character should also be treated as a space
    }
}