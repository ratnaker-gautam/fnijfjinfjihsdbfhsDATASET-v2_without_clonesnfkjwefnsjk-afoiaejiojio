//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a character in ASCII art
void printChar(char c) {
    switch (c) {
        case 'A':
            printf("    A   \n");
            printf("   A A  \n");
            printf("  AAAAA \n");
            printf(" A     A\n");
            printf("A       A\n");
            break;
        case 'B':
            printf("BBBBB  \n");
            printf("B    B \n");
            printf("BBBBB  \n");
            printf("B    B \n");
            printf("BBBBB  \n");
            break;
        case 'C':
            printf("  CCCCC  \n");
            printf(" C      \n");
            printf("C       \n");
            printf(" C      \n");
            printf("  CCCCC  \n");
            break;
        case 'D':
            printf("DDDDDD  \n");
            printf("D    D  \n");
            printf("D     D \n");
            printf("D    D  \n");
            printf("DDDDDD  \n");
            break;
        // Add more characters as needed
        default:
            printf("Character %c is not supported in ASCII art yet.\n", c);
            break;
    }
}

// Function to convert the input text to ASCII art
void textToAsciiArt(const char *text) {
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        // Convert to uppercase for uniformity
        if (c >= 'a' && c <= 'z') {
            c -= ('a' - 'A');
        }
        // Print the character
        printChar(c);
    }
}

int main() {
    char input[100];

    // Taking input from user
    printf("Enter text to generate ASCII art (up to 99 characters): ");
    fgets(input, sizeof(input), stdin);

    // Removing newline character if present
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    // Generate ASCII art
    printf("\nGenerated ASCII Art:\n");
    textToAsciiArt(input);

    return 0;
}