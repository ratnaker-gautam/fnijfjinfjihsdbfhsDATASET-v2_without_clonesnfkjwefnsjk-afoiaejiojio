//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void printCharacterInASCII(char character);
void printTextInASCII(const char* text);
void clearBuffer();

int main() {
    char inputText[256];

    printf("Welcome to the Ada Lovelace ASCII Art Generator!\n");
    printf("Please enter a line of text (max 255 characters): ");
    fgets(inputText, sizeof(inputText), stdin);
    clearBuffer();

    // Remove newline character from input
    inputText[strcspn(inputText, "\n")] = 0;

    printf("\nHere is your ASCII Art representation:\n\n");
    printTextInASCII(inputText);

    return 0;
}

void printCharacterInASCII(char character) {
    // Defining ASCII art for each character
    switch(character) {
        case 'A':
        case 'a':
            printf("    /\ \n");
            printf("   /  \\\n");
            printf("  /____\\\n");
            printf(" |      |\n");
            printf(" |  []  |\n\n");
            break;
        case 'B':
        case 'b':
            printf(" |\\     \n");
            printf(" | \\    \n");
            printf(" |  \\___\n");
            printf(" |  |   \\\n");
            printf(" |__/    \\\n\n");
            break;
        case 'C':
        case 'c':
            printf("   _____ \n");
            printf("  / ____|\n");
            printf(" | |     \n");
            printf(" | |____ \n");
            printf("  \\_____|\n\n");
            break;
        case 'D':
        case 'd':
            printf("   ____  \n");
            printf("  |  _ \\ \n");
            printf("  | | | |\n");
            printf("  | |_| |\n");
            printf("   \\____|\n\n");
            break;
        case 'E':
        case 'e':
            printf("  ______ \n");
            printf(" |  ____|\n");
            printf(" | |    \n");
            printf(" | |____ \n");
            printf(" |______|\n\n");
            break;
        case 'F':
        case 'f':
            printf("  ______ \n");
            printf(" |  ____|\n");
            printf(" | |    \n");
            printf(" | |____ \n");
            printf(" |______|\n\n");
            break;
        case ' ': // Space
            printf("\n");
            break;
        default:
            printf(" Unsupported character: %c\n\n", character);
    }
}

void printTextInASCII(const char* text) {
    for (int i = 0; text[i] != '\0'; i++) {
        printCharacterInASCII(text[i]);
    }
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}