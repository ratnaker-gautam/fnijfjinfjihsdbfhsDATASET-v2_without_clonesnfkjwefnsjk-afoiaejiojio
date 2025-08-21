//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants to define the style and size of output
#define MAX_LENGTH 100
#define LETTER_HEIGHT 5
#define TOTAL_CHARACTERS 128

// ASCII Art representation of each character in a simple "Banner" style
const char *ascii_art[TOTAL_CHARACTERS][LETTER_HEIGHT] = {
    // Space
    {" ", " ", " ", " ", " "},
    // Add more characters as needed...
    
    // Define representation for capital letters A-Z
    ['A'] = {
        "  /\\  ",
        " /  \\ ",
        "/____\\",
        "|    |",
        "|    |"
    },
    ['B'] = {
        "|\\    ",
        "| \\   ",
        "|  \\  ",
        "|__/  ",
        "|____|"
    },
    // Continue to add all other characters...
    ['C'] = {
        "  ___ ",
        " /   \\",
        "|     ",
        " \\___/",
        "      "
    },
    // Adding lowercase a-z
    ['a'] = {
        "     ",
        "  __ ",
        " / _|",
        "| |_ ",
        " \\__|"
    },
    // Add more characters as needed...
    
    // Punctuation and numbers
    ['1'] = {
        "  __ ",
        " /_ |",
        "  | |",
        "  | |",
        "  |_|"
    }
    // Add more as required...
};

// Function to print ASCII art
void print_ascii_art(const char *input) {
    int i, j;
    int length = strlen(input);
    
    // Loop through height of each character
    for (j = 0; j < LETTER_HEIGHT; j++) {
        for (i = 0; i < length; i++) {
            char c = input[i];
            if (c < 0 || c >= TOTAL_CHARACTERS) {
                // Print space for unsupported characters
                printf("      "); 
            } else {
                // Print the specific row of the character's ASCII art
                printf("%s", ascii_art[(int)c][j]);
            }
            // Space between characters
            printf("  ");
        }
        // New line after processing a row
        printf("\n");
    }
}

// Main function to handle user input
int main() {
    char input[MAX_LENGTH];

    printf("Enter text to convert to ASCII art (max %d characters): ", MAX_LENGTH);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("\nASCII Art Output:\n\n");
    print_ascii_art(input);

    return 0;
}