//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to convert a character to ASCII art
void printAsciiArt(char c) {
    switch(c) {
        case 'A': case 'a':
            printf("   /\\  \n");
            printf("  /  \\ \n");
            printf(" /____\\ \n");
            printf("/      \\ \n");
            break;
        case 'B': case 'b':
            printf("|\\     \n");
            printf("| |__  \n");
            printf("|  __| \n");
            printf("| |___ \n");
            printf("|______| \n");
            break;
        case 'C': case 'c':
            printf("  ____  \n");
            printf(" / ___| \n");
            printf("| |     \n");
            printf("| |___  \n");
            printf(" \\____| \n");
            break;
        case 'D': case 'd':
            printf("|\\      \n");
            printf("| |\\     \n");
            printf("| | |    \n");
            printf("| | |___ \n");
            printf("| |_____| \n");
            break;
        // Add cases for more characters as needed
        default:
            printf("Character %c is not supported for ASCII art. \n", c);
            break;
    }
}

int main() {
    // The program starts here!
    printf("Welcome to the ASCII Art Generator! 🎉\n");
    char input[100];
    
    // Ask user for input
    printf("Please enter a string (up to 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if it exists
    input[strcspn(input, "\n")] = 0;  
    
    printf("Here's your ASCII art representation:\n");
    
    // Convert each character of the input string to ASCII art
    for(int i = 0; i < strlen(input); i++) {
        char currentChar = input[i];
        printf("Character: '%c'\n", currentChar);
        printAsciiArt(currentChar);
        printf("\n");
    }

    printf("Thank you for using the ASCII Art Generator! Bye! 🎈\n");
    return 0;
}