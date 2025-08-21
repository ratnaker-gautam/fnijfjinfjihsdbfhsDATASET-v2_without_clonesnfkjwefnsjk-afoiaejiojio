//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a character to an ASCII art representation
void printAsciiArt(char c) {
    switch(c) {
        case 'A':
            printf("  A  \n");
            printf(" A A \n");
            printf("AAAAA\n");
            printf("A   A\n");
            printf("A   A\n");
            break;
        case 'B':
            printf("BBBB \n");
            printf("B   B\n");
            printf("BBBB \n");
            printf("B   B\n");
            printf("BBBB \n");
            break;
        case 'C':
            printf(" CCC \n");
            printf("C   C\n");
            printf("C    \n");
            printf("C   C\n");
            printf(" CCC \n");
            break;
        // Add more cases for other alphabet letters
        // ...
        case ' ':
            printf("\n");
            break;
        default:
            printf("    \n");
    }
}

// Function to convert a string to ASCII art
void stringToAsciiArt(const char* str) {
    for(int i = 0; i < strlen(str); i++) {
        printAsciiArt(str[i]);
        // A small gap for better appearance
        printf("\n");
    }
}

int main() {
    char input[100];

    // Visionary message
    printf("Welcome to the Ascending ASCIIfication Matrix! \n");
    printf("Enter a string to immerse into the world of ASCII art: ");

    // Read input
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    // Convert the input string to ASCII art
    printf("Your string in ASCII art:\n\n");
    stringToAsciiArt(input);

    // Inspirational note
    printf("Every character counts in the realm of creation!\n");
    printf("Let your creativity soar, with every stroke of brilliance!\n");
  
    return 0;
}