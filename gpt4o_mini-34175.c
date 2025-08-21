//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 128
#define ART_HEIGHT 5

void createArt(char *input);
void printLine(char c, int line);
void printArtCharacter(char c, int line);

int main() {
    char input[MAX_LINE_LENGTH];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a line of text (up to 127 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from fgets
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    // Call function to create ASCII Art
    createArt(input);
    
    return 0;
}

void createArt(char *input) {
    int i, j;
    int length = strlen(input);

    printf("\nHere is your ASCII Art:\n\n");
    
    for (i = 0; i < ART_HEIGHT; i++) {
        for (j = 0; j < length; j++) {
            printArtCharacter(input[j], i);
        }
        printf("\n");
    }
}

void printArtCharacter(char c, int line) {
    switch (toupper(c)) {
        case 'A':
            printLine('A', line);
            break;
        case 'B':
            printLine('B', line);
            break;
        case 'C':
            printLine('C', line);
            break;
        case 'D':
            printLine('D', line);
            break;
        case 'E':
            printLine('E', line);
            break;
        case 'F':
            printLine('F', line);
            break;
        case 'G':
            printLine('G', line);
            break;
        case 'H':
            printLine('H', line);
            break;
        case 'I':
            printLine('I', line);
            break;
        case 'J':
            printLine('J', line);
            break;
        case 'K':
            printLine('K', line);
            break;
        case 'L':
            printLine('L', line);
            break;
        case 'M':
            printLine('M', line);
            break;
        case 'N':
            printLine('N', line);
            break;
        case 'O':
            printLine('O', line);
            break;
        case 'P':
            printLine('P', line);
            break;
        case 'Q':
            printLine('Q', line);
            break;
        case 'R':
            printLine('R', line);
            break;
        case 'S':
            printLine('S', line);
            break;
        case 'T':
            printLine('T', line);
            break;
        case 'U':
            printLine('U', line);
            break;
        case 'V':
            printLine('V', line);
            break;
        case 'W':
            printLine('W', line);
            break;
        case 'X':
            printLine('X', line);
            break;
        case 'Y':
            printLine('Y', line);
            break;
        case 'Z':
            printLine('Z', line);
            break;
        case ' ':
            printf("     "); // Space for gaps
            break;
        default:
            printLine('?', line); // Unknown character
            break;
    }
}

void printLine(char c, int line) {
    // Simplistic representation of characters
    switch (line) {
        case 0:
            printf("  %c%c%c  ", c, c, c);
            break;
        case 1:
            printf(" %c   %c ", c, c);
            break;
        case 2:
            printf(" %c%c%c%c%c ", c, c, c, c, c);
            break;
        case 3:
            printf("     %c  ", c);
            break;
        case 4:
            printf("  %c%c%c  ", c, c, c);
            break;
        default:
            break;
    }
}