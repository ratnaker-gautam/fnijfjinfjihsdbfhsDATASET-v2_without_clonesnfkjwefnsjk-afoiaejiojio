//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a character to ASCII art
void charToAsciiArt(char c) {
    switch (c) {
        case 'A':
        case 'a':
            printf("    /\ \ \n");
            printf("   /  \ \ \n");
            printf("  /____\ \ \n");
            printf(" /      \ \ \n");
            printf("/        \ \ \n");
            break;
        
        case 'B':
        case 'b':
            printf("  _____ \n");
            printf(" |  __ \\\n");
            printf(" | |__) |\n");
            printf(" |  _  / \n");
            printf(" | | \\ \\\n");
            printf(" |_|  \\_\\\n");
            break;
            
        case 'C':
        case 'c':
            printf("   _____ \n");
            printf("  / ____|\n");
            printf(" | |     \n");
            printf(" | |     \n");
            printf(" | |____ \n");
            printf("  \\_____| \n");
            break;

        case 'D':
        case 'd':
            printf("  _____ \n");
            printf(" |  __ \\\n");
            printf(" | |  | |\n");
            printf(" | |  | |\n");
            printf(" | |__| |\n");
            printf(" |_____/ \n");
            break;
            
        // Add more characters as needed.
        
        default:
            printf(" Unsupported character: %c \n", c);
    }
}

// Function to convert string to ASCII art
void stringToAsciiArt(const char* str) {
    for (int i = 0; i < strlen(str); i++) {
        charToAsciiArt(str[i]);
        printf("\n");  // new line after each character's art
    }
}

int main() {
    char inputStr[100];
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Please enter a string (up to 99 characters): ");
    fgets(inputStr, sizeof(inputStr), stdin);
    
    // Remove newline character from the input string.
    inputStr[strcspn(inputStr, "\n")] = 0; 

    printf("\nYour ASCII art representation:\n\n");
    stringToAsciiArt(inputStr);
    
    return 0;
}