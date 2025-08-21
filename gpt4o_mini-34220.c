//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define ASCII_WIDTH 8
#define ASCII_HEIGHT 5

// Define ASCII Art characters for creating the art
const char *ascii_art[128][ASCII_HEIGHT] = {
    ['A'] = {
        "        ",
        "   /\\   ",
        "  /__\\  ",
        " /    \\ ",
        "/_/\\_/\\_\\"
    },
    ['B'] = {
        "        ",
        "|\\      ",
        "| |\\    ",
        "|_|/    ",
        "     \\__"
    },
    ['C'] = {
        "        ",
        "  ____  ",
        " / __ \\ ",
        "| |  | |",
        " \\____/ "
    },
    // ... Add other letters A-Z and special characters as needed ...
    ['Z'] = {
        "        ",
        "  ______ ",
        "     __\\_",
        "   _|__  |",
        " |_______|"
    },
    [' '] = {
        "        ",
        "        ",
        "        ",
        "        ",
        "        "
    }
};

// Function to convert text to ASCII art
void text_to_ascii(const char *text) {
    int len = strlen(text);
    // Loop through each character in text
    for (int row = 0; row < ASCII_HEIGHT; ++row) {
        for (int i = 0; i < len; ++i) {
            char c = text[i];
            if (c >= 0 && c < 128 && ascii_art[c][row] != NULL) {
                printf("%s", ascii_art[c][row]);
            } else {
                // Handle unsupported characters
                printf("        ");
            }
        }
        printf("\n"); // Move to the next row after processing a line
    }
}

// Main function
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter text to convert to ASCII Art (max %d characters):\n", MAX_INPUT - 1);
    fgets(input, MAX_INPUT, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // Display ASCII Art
    text_to_ascii(input);

    return 0;
}