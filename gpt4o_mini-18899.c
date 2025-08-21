//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define ASCII_ART_SIZE 128

// Function to convert characters into ASCII art representation
void charToAsciiArt(char ch, char *art) {
    switch (ch) {
        case 'A':
        case 'a':
            strcpy(art, "    A\n   A A\n  AAAAA\n A       A\nA         A\n");
            break;
        case 'B':
        case 'b':
            strcpy(art, "BBBBB\nB    B\nBBBBB\nB    B\nBBBBB\n");
            break;
        case 'C':
        case 'c':
            strcpy(art, " CCCCC\nC     \nC     \nC     \n CCCCC\n");
            break;
        case 'D':
        case 'd':
            strcpy(art, "DDDDD\nD    D\nD    D\nD    D\nDDDDD\n");
            break;
        case 'E':
        case 'e':
            strcpy(art, "EEEEE\nE    \nEEEEE\nE    \nEEEEE\n");
            break;
        case 'F':
        case 'f':
            strcpy(art, "FFFFF\nF    \nFFFFF\nF    \nF    \n");
            break;
        case 'G':
        case 'g':
            strcpy(art, " GGGGG\nG     \nG  GGG\nG     G\n GGGGG\n");
            break;
        case 'H':
        case 'h':
            strcpy(art, "H    H\nH    H\nHHHHHH\nH    H\nH    H\n");
            break;
        case 'I':
        case 'i':
            strcpy(art, "IIIII\n  I  \n  I  \n  I  \nIIIII\n");
            break;
        case 'J':
        case 'j':
            strcpy(art, "JJJJJ\n    J\n    J\nJ   J\n JJJ \n");
            break;
        // Add more characters as needed
        case ' ':
            strcpy(art, "\n\n\n\n\n");
            break;
        default:
            strcpy(art, "?"); // for unknown characters
            break;
    }
}

void printAsciiArt(char *input) {
    char art[MAX_LINE_LENGTH];
    char *line[MAX_LINE_LENGTH];
    
    for (int row = 0; row < 5; row++) { // Assuming each letter takes 5 lines
        for (int i = 0; input[i] != '\0'; i++) {
            charToAsciiArt(input[i], art);
            // Print the row of ASCII art
            for (int j = 0; j < strlen(art); j++) {
                if (art[j] == '\n') {
                    printf("\n");
                    break;
                }
                // Print only the specific row
                if (j >= row * (MAX_LINE_LENGTH + 1) && j < (row + 1) * (MAX_LINE_LENGTH + 1)) {
                    putchar(art[j]);
                }
            }
        }
    }
}

int main() {
    char input[MAX_LINE_LENGTH];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Please enter a string (max %d characters, only A-Z, a-z): ", MAX_LINE_LENGTH - 1);
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = 0;

    // Print the ASCII Art representation
    printAsciiArt(input);

    return 0;
}