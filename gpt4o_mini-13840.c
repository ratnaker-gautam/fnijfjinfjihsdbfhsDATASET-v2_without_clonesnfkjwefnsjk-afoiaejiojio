//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100

// Function to convert a character to ASCII art representation
void printAsciiArt(char c) {
    switch (c) {
        case 'A':
        case 'a':
            printf("   *   \n");
            printf("  * *  \n");
            printf(" ***** \n");
            printf(" *   * \n");
            printf(" *   * \n");
            break;
        case 'B':
        case 'b':
            printf(" ***** \n");
            printf(" *   * \n");
            printf(" ***** \n");
            printf(" *   * \n");
            printf(" ***** \n");
            break;
        case 'C':
        case 'c':
            printf("  **** \n");
            printf(" *     \n");
            printf(" *     \n");
            printf(" *     \n");
            printf("  **** \n");
            break;
        case 'D':
        case 'd':
            printf(" ***** \n");
            printf(" *   * \n");
            printf(" *   * \n");
            printf(" *   * \n");
            printf(" ***** \n");
            break;
        case 'E':
        case 'e':
            printf(" ***** \n");
            printf(" *     \n");
            printf(" ***** \n");
            printf(" *     \n");
            printf(" ***** \n");
            break;
        // Add more letters as needed...
        case 'Z':
        case 'z':
            printf(" ***** \n");
            printf("   *   \n");
            printf("  *    \n");
            printf(" *     \n");
            printf(" ***** \n");
            break;
        case ' ':
            printf("       \n");
            printf("       \n");
            printf("       \n");
            printf("       \n");
            printf("       \n");
            break;
        default:
            printf("        \n");
            printf("        \n");
            printf("        \n");
            printf("        \n");
            printf("        \n");
            break;
    }
}

// Main ASCII art generator function
void generateAsciiArt(const char* input) {
    printf("\nHere is your cheerful ASCII art representation:\n\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < strlen(input); j++) {
            char c = input[j];
            switch (i) {
                case 0: printAsciiArt(c); break;
                case 1: printAsciiArt(c); break;
                case 2: printAsciiArt(c); break;
                case 3: printAsciiArt(c); break;
                case 4: printAsciiArt(c); break;
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];
    
    printf("Welcome to the ASCII art generator! 🥳\n");
    printf("Please enter a cheerful message (Max %d characters):\n", MAX_INPUT - 1);
    
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove the newline character

    // Ensure that the input is not too long
    if (strlen(input) >= MAX_INPUT) {
        printf("Oops! Your message is too long. Please try again with fewer characters.\n");
        return 1;
    }

    generateAsciiArt(input);

    printf("Thank you for using the ASCII art generator! Have a wonderful day! 🌈\n");
    return 0;
}