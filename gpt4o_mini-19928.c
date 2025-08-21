//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to convert a character to its ASCII art representation
void charToAsciiArt(char c) {
    // Define ASCII art representations for a limited set of characters
    switch(c) {
        case 'A':
        case 'a':
            printf("  /\\  \n");
            printf(" /  \\ \n");
            printf("/____\\\n");
            printf("|    |\n");
            break;
        case 'B':
        case 'b':
            printf("|\\     \n");
            printf("| \\__  \n");
            printf("|   |  \n");
            printf("|__/   \n");
            break;
        case 'C':
        case 'c':
            printf("  ____ \n");
            printf(" / ___|\n");
            printf("| |    \n");
            printf(" \\____|\n");
            break;
        case 'D':
        case 'd':
            printf("|\\    \n");
            printf("| \\___\n");
            printf("|    |\n");
            printf("|____/\n");
            break;
        case 'E':
        case 'e':
            printf(" ______\n");
            printf("|      \n");
            printf("|______ \n");
            printf("|______/ \n");
            break;
        case ' ': // Space character
            printf("\n");
            break;
        default:
            printf("Character '%c' not supported\n", c);
            break;
    }
}

// Function to convert a string to ASCII art
void stringToAsciiArt(const char* input) {
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        charToAsciiArt(input[i]);
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    printf("ASCII Art Representation:\n");
    stringToAsciiArt(input);

    return 0;
}