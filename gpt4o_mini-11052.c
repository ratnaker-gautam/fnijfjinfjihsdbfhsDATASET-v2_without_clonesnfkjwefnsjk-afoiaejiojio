//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH  80
#define ASCII_HEIGHT 25

void clearScreen() {
    // Clear the console screen
    printf("\033[H\033[J");
}

void printBanner() {
    // Display a decorative banner
    printf("****************************************\n");
    printf("       C Text to ASCII Art Generator     \n");
    printf("****************************************\n");
}

void convertCharToASCIIArt(char c, char art[ASCII_HEIGHT][ASCII_WIDTH]) {
    // Simple representation of characters from A-Z, space and . with ASCII art
    switch (c) {
        case 'A':
            strcpy(art[0], "    /\\     ");
            strcpy(art[1], "   /  \\    ");
            strcpy(art[2], "  /____\\   ");
            strcpy(art[3], " /      \\  ");
            strcpy(art[4], "/        \\ ");
            break;
        case 'B':
            strcpy(art[0], " |\"\"\"\\    ");
            strcpy(art[1], " |    |    ");
            strcpy(art[2], " |\"\"\"/    ");
            strcpy(art[3], " |    \\    ");
            strcpy(art[4], " |____/    ");
            break;
        case 'C':
            strcpy(art[0], "   _____   ");
            strcpy(art[1], "  /     \\  ");
            strcpy(art[2], " |        ");
            strcpy(art[3], "  \\_____  ");
            strcpy(art[4], "         \\ ");
            break;
        case ' ':
            strcpy(art[0], "           ");
            strcpy(art[1], "           ");
            strcpy(art[2], "           ");
            strcpy(art[3], "           ");
            strcpy(art[4], "           ");
            break;
        case '.':
            strcpy(art[0], "           ");
            strcpy(art[1], "           ");
            strcpy(art[2], "           ");
            strcpy(art[3], "     *     ");
            strcpy(art[4], "           ");
            break;
        default:
            // If character is not defined, fill with empty space
            for (int i = 0; i < ASCII_HEIGHT; i++) {
                strcpy(art[i], "           ");
            }
            break;
    }
}

void printASCIIArt(char art[ASCII_HEIGHT][ASCII_WIDTH], int height) {
    // Print the ASCII Art
    for (int i = 0; i < height; i++) {
        printf("%s\n", art[i]);
    }
}

void convertStringToASCIIArt(const char *string) {
    int length = strlen(string);
    char art[ASCII_HEIGHT][ASCII_WIDTH];
    
    // Iterate through each character in the string
    for (int i = 0; i < length; i++) {
        char currentArt[ASCII_HEIGHT][ASCII_WIDTH];
        convertCharToASCIIArt(string[i], currentArt);

        // Print ASCII art for current character
        printASCIIArt(currentArt, 5);
        printf("\n");
    }
}

int main() {
    char inputString[100];

    clearScreen();
    printBanner();

    printf("Enter a string (max 99 characters): ");
    fgets(inputString, sizeof(inputString), stdin);
    inputString[strcspn(inputString, "\n")] = '\0'; // Remove newline character

    // Convert the user input to ASCII art
    convertStringToASCIIArt(inputString);

    printf("\nPress any key to exit...\n");
    getchar(); // Wait for user to press a key

    return 0;
}