//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

// Function to convert a character to ASCII art
void printCharArt(char c) {
    // ASCII art representation stored in a 2D array
    const char *asciiArt[128][5] = {
        ['A'] = {"   /\\   ", "  /  \\  ", " / /\\ \\ ", "/_/  \\_\\"},
        ['B'] = {"|\\  /|  ", "| \\/ |  ", "|  | |  ", "|_/\\_|  "},
        ['C'] = {"  ____  ", " / ___| ", "| |     ", " \\____| "},
        // Add more characters as needed...
        [' '] = {"        ", "        ", "        ", "        "},
        // Complete the alphabet as needed...
    };

    if (c < 0 || c >= 128 || asciiArt[c][0] == NULL) {
        // Character not in ASCII art definition
        for (int i = 0; i < 5; i++) {
            if (i == 0) {
                printf("%c\n", c);
            } else {
                printf("???\n");
            }
        }
    } else {
        // Print the ASCII art for the character
        for (int i = 0; i < 5; i++) {
            printf("%s\n", asciiArt[c][i]);
        }
    }
}

// Function to generate ASCII art for a given string
void generateAsciiArt(const char *input) {
    // Process each character in the input string
    for (int row = 0; row < 5; row++) {
        for (const char *p = input; *p != '\0'; p++) {
            printCharArt(*p);
        }
        printf("\n");
    }
}

int main() {
    char input[256];

    printf("Enter a string to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    printf("\nASCII Art Representation:\n");
    generateAsciiArt(input);

    return 0;
}