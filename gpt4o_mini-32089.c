//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to display ASCII art for each character
void displayCharAscii(char c) {
    // ASCII Art representations based on character
    switch (c) {
        case 'A':
            printf("   /\\  \n");
            printf("  /  \\ \n");
            printf(" /____\\\n");
            printf("/      \\\n");
            printf("/        \\\n");
            break;
        case 'B':
            printf("|\\    /|\n");
            printf("|  \\  | |\n");
            printf("|  /  | |\n");
            printf("|/____| |\n");
            break;
        case 'C':
            printf("  ____\n");
            printf(" / __ \\\n");
            printf("| |  | |\n");
            printf(" \\____/\n");
            break;
        case 'D':
            printf("|\\      \n");
            printf("|  \\     \n");
            printf("|   |_____ \n");
            printf("|    |    |\n");
            break;
        case 'E':
            printf(" _______\n");
            printf("|  ____|\n");
            printf("| |___ \n");
            printf("|____  \\\n");
            printf(" ____|  |\n");
            break;
        // You can expand more cases for other letters here...
        default:
            printf("      \n");
            printf("      \n");
            printf("      \n");
            printf("      \n");
            break;
    }
}

// Function to convert a given string to ASCII art
void stringToAsciiArt(const char *input) {
    size_t length = strlen(input);
    for (size_t i = 0; i < length; i++) {
        char ch = input[i];
        // Assuming only uppercase letters for simplicity
        if (ch >= 'A' && ch <= 'Z') {
            displayCharAscii(ch);
        } else {
            printf("Character %c not supported.\n", ch);
        }
    }
}

// Main function
int main() {
    char input[100];
    printf("Enter a string of uppercase letters (A-Z): ");
    fgets(input, sizeof(input), stdin);
    // Remove newline character if exists
    input[strcspn(input, "\n")] = '\0';
    
    printf("\nConverting to ASCII art...\n");
    stringToAsciiArt(input);

    return 0;
}