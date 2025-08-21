//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Function declarations
void printAsciiArt(char *text);
void generateAsciiArt(char ch);

int main() {
    char inputText[256];
    printf("Welcome to the C Text to ASCII Art Generator!\n");
    printf("Enter the text you want to convert to ASCII art (max 255 characters): ");
    
    fgets(inputText, sizeof(inputText), stdin);

    // Print the ASCII art of the input text
    printAsciiArt(inputText);
    
    return 0;
}

void printAsciiArt(char *text) {
    printf("\nGenerated ASCII Art:\n");
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] != '\n') { // Ignore newline character
            generateAsciiArt(text[i]);
        } else {
            printf("\n"); // Handle newlines in the input
        }
    }
    printf("\n");
}

void generateAsciiArt(char ch) {
    switch (ch) {
        case 'a':
        case 'A':
            printf("    /\ \n");
            printf("   /__\\ \n");
            printf("  /____\\ \n");
            printf(" /      \\ \n");
            printf("/        \\ \n");
            break;
        
        case 'b':
        case 'B':
            printf("|\"----/\n");
            printf("|      |\n");
            printf("|_____/ \n");
            printf("|      |\n");
            printf("|      |\n");
            break;
        
        case 'c':
        case 'C':
            printf("  ____  \n");
            printf(" /    \\ \n");
            printf("|      | \n");
            printf(" \\____/ \n");
            break;

        case 'd':
        case 'D':
            printf("|\"----\\ \n");
            printf("|      |\n");
            printf("|      |\n");
            printf("|______/\n");
            break;

        case 'e':
        case 'E':
            printf("  ______  \n");
            printf(" |     /  \n");
            printf(" |____/   \n");
            printf(" |     \\  \n");
            printf("  \\____|  \n");
            break;

        case 'f':
        case 'F':
            printf("  _____  \n");
            printf(" |  __|  \n");
            printf(" | |     \n");
            printf(" | |     \n");
            printf(" |_|     \n");
            break;

        case 'g':
        case 'G':
            printf("  ____  \n");
            printf(" /    \\ \n");
            printf("|  __  |\n");
            printf(" \\____/ \n");
            printf("    \\ \\ \n");
            break;
        
        case 'h':
        case 'H':
            printf("|\\    /|\n");
            printf("| \\  / |\n");
            printf("|  \\/  |\n");
            printf("|      |\n");
            printf("|      |\n");
            break;

        case 'i':
        case 'I':
            printf("  ___  \n");
            printf(" |_ _| \n");
            printf("  | |  \n");
            printf("  | |  \n");
            printf(" |_|   \n");
            break;

        case 'j':
        case 'J':
            printf("  ____  \n");
            printf("    __| \n");
            printf("   |  | \n");
            printf("   |__| \n");
            break;

        case 'k':
        case 'K':
            printf("|\\    / \n");
            printf("| \\  |  \n");
            printf("|  \\/   \n");
            printf("|       \n");
            printf("|       \n");
            break;

        case 'l':
        case 'L':
            printf("|      | \n");
            printf("|      | \n");
            printf("|______| \n");
            break;

        case 'm':
        case 'M':
            printf("|\\    /|\n");
            printf("| \\  / |\n");
            printf("|  \\/  |\n");
            printf("|      |\n");
            printf("|      |\n");
            break;

        case 'n':
        case 'N':
            printf("|\\    /|\n");
            printf("| \\  / |\n");
            printf("|  \\/  |\n");
            printf("|      |\n");
            printf("|      |\n");
            break;

        case 'o':
        case 'O':
            printf("  ____  \n");
            printf(" /    \\ \n");
            printf("|      |\n");
            printf(" \\____/ \n");
            break;

        case ' ':
            printf("        \n");
            break;

        default:
            printf("Character '%c' not supported in ASCII art.\n", ch);
            break;
    }
}