//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

// Function to convert a character to its ASCII art representation
void printAsciiArt(char c) {
    switch (c) {
        case 'A':
        case 'a':
            printf("   /\\   \n");
            printf("  /  \\  \n");
            printf(" /____\\ \n");
            printf("/      \\\n");
            break;
        case 'B':
        case 'b':
            printf("|\\     \n");
            printf("| \\    \n");
            printf("| |___ \n");
            printf("|_____|\n");
            break;
        case 'C':
        case 'c':
            printf("  ____  \n");
            printf(" / __ \\ \n");
            printf("| |  | |\n");
            printf(" \\____/ \n");
            break;
        case 'D':
        case 'd':
            printf("|\\     \n");
            printf("| \\    \n");
            printf("|  |___\n");
            printf("|_____|\n");
            break;
        // Include cases for more letters, digits,
        // and special characters as needed...

        default:
            printf("%c \n", c); // Prints character if there's no art
            break;
    }
}

void printWelcomeMessage() {
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a string (max %d characters): \n", MAX_INPUT_LENGTH);
}

int main() {
    char input[MAX_INPUT_LENGTH + 1]; // +1 for null terminator

    printWelcomeMessage();

    // Read the input string
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from input
        input[strcspn(input, "\n")] = 0;

        int length = strlen(input);
        printf("\nYour ASCII Art:\n");
        for (int i = 0; i < length; i++) {
            printAsciiArt(input[i]);
        }
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}