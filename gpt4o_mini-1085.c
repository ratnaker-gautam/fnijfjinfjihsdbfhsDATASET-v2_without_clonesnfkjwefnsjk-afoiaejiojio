//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: retro
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_ASCII_SIZE 10

// Function to convert a character to its ASCII art representation
void printAsciiArt(char ch) {
    switch (ch) {
        case 'A':
        case 'a':
            printf("    /\\    \n");
            printf("   /  \\   \n");
            printf("  /----\\  \n");
            printf(" /      \\ \n");
            printf("/        \\\n");
            break;
        case 'B':
        case 'b':
            printf("|\\       \n");
            printf("| \\      \n");
            printf("| |---   \n");
            printf("| |   |  \n");
            printf("|/____|  \n");
            break;
        case 'C':
        case 'c':
            printf("  ______  \n");
            printf(" /      \\ \n");
            printf("|        |\n");
            printf(" \\______| \n");
            break;
        case 'D':
        case 'd':
            printf("|\\       \n");
            printf("| \\      \n");
            printf("|  |---  \n");
            printf("|  |   | \n");
            printf("|_/____| \n");
            break;
        case 'E':
        case 'e':
            printf("|-----\\  \n");
            printf("|      | \n");
            printf("|------  \n");
            printf("|      | \n");
            printf("|______| \n");
            break;
        case 'F':
        case 'f':
            printf("|-----\\  \n");
            printf("|      | \n");
            printf("|------  \n");
            printf("|      | \n");
            printf("|      | \n");
            break;
        case 'G':
        case 'g':
            printf("  ______  \n");
            printf(" /      \\ \n");
            printf("|        |\n");
            printf("|    __  |\n");
            printf(" \\_____| \n");
            break;
        // Add more cases for other characters as needed
        default:
            printf("   [ %c ]  \n", ch);
            break;
    }
}

// Function to generate ASCII art representation of a string
void generateAsciiArt(char* input) {
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        printAsciiArt(input[i]);
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("***********************************\n");
    printf("* Welcome to ASCII Art Generator! *\n");
    printf("***********************************\n");
    printf("Enter a string (max %d characters): ", MAX_INPUT_SIZE - 1);
    
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove new line character

    printf("\nGenerating ASCII art for: '%s'\n\n", input);
    generateAsciiArt(input);

    printf("***********************************\n");
    printf("* Thank you for using our program!*\n");
    printf("***********************************\n");

    return 0;
}