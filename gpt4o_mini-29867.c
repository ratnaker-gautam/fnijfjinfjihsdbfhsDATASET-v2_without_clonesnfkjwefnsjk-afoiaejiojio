//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes for drawing letters in ASCII
void drawA();
void drawB();
void drawC();
void drawSpace();
void drawChar(char c);

// Main function
int main() {
    char input[100];

    printf("Welcome to the Text to ASCII Art Generator!\n");
    printf("Please enter a string (up to 99 characters): ");
    
    fgets(input, sizeof(input), stdin);  // Read a line of input
    input[strcspn(input, "\n")] = 0;  // Remove the newline character

    printf("\nHere is your input in ASCII Art:\n\n");
    
    for (int i = 0; input[i] != '\0'; i++) {
        drawChar(input[i]); // Draw each character
    }

    printf("\nThank you for using the ASCII Art Generator!\n");
    return 0;
}

// Function to draw the character 'A'
void drawA() {
    printf("   A   \n");
    printf("  A A  \n");
    printf(" AAAAA \n");
    printf("A     A\n");
}

// Function to draw the character 'B'
void drawB() {
    printf("BBBBB \n");
    printf("B    B\n");
    printf("BBBBB \n");
    printf("B    B\n");
    printf("BBBBB \n");
}

// Function to draw the character 'C'
void drawC() {
    printf(" CCC  \n");
    printf("C   C \n");
    printf("C     \n");
    printf("C   C \n");
    printf(" CCC  \n");
}

// Function to draw space
void drawSpace() {
    printf("\n");
}

// Function to draw each character based on its ASCII value
void drawChar(char c) {
    switch (c) {
        case 'A':
        case 'a':
            drawA();
            break;
        case 'B':
        case 'b':
            drawB();
            break;
        case 'C':
        case 'c':
            drawC();
            break;
        case ' ':
            drawSpace();
            break;
        default:
            printf("Character '%c' is not supported yet.\n", c);
            break;
    }
}