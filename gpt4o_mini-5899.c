//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void printAsciiArt(const char *str);
void printArtLine(char ch, int count);

int main() {
    char input[MAX_LINE_LENGTH];

    printf("🎉 Welcome to the C Text to ASCII Art Generator! 🎉\n\n");
    printf("Please enter the text to convert into ASCII art (up to 1023 characters):\n");
    
    // Get input from the user
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Print the ASCII Art
    printf("\nHere is your text in ASCII art:\n\n");
    printAsciiArt(input);

    printf("\n🎊 Thank you for using our ASCII art generator! 🎊\n");
    return 0;
}

// Function to print ASCII art representation of each character
void printAsciiArt(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];

        if (ch == ' ') {
            printArtLine(' ', 4);  // Space representation
            continue;
        }

        // Print a simple block representation of the character
        printf("Character: '%c'\n", ch);
        printArtLine(ch, 5);  // Print the character 5 times for height
        printf("\n");
    }
}

// Function to print a single line of ASCII art
void printArtLine(char ch, int count) {
    for (int i = 0; i < count; i++) {
        printf("%c", ch);
    }
    printf("\n");
}