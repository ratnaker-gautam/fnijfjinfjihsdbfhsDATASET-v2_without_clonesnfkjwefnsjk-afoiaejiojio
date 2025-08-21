//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_ART_WIDTH 8
#define ASCII_ART_HEIGHT 8

// ASCII character representations in a bitmap-like style
const char *asciiArt[] = {
    "   ##   ", // 'A'
    "  #  #  ", // 'B'
    "  ##    ", // 'C'
    "  # #   ", // 'D'
    " #####  ", // 'E'
    " ##     ", // 'F'
    "   ###  ", // 'G'
    " #   #  ", // 'H'
    "   #    ", // 'I'
    "    ##  ", // 'J'
    " #  #   ", // 'K'
    " ##     ", // 'L'
    " #   #  ", // 'M'
    " #   #  ", // 'N'
    "  ###   ", // 'O'
    " ####   ", // 'P'
    "    ##  ", // 'Q'
    " ####   ", // 'R'
    "  ####  ", // 'S'
    " ####   ", // 'T'
    " #   #  ", // 'U'
    " #   #  ", // 'V'
    "#### ### ", // 'W'
    " ## ##  ", // 'X'
    "#    #  ", // 'Y'
    " # #    ", // 'Z'
    "  #  #  ", // ' '
    "  ##    ", // '0'
    "   #    ", // '1'
    "  ###   ", // '2'
    "  ###   ", // '3'
    " #  #   ", // '4'
    "  ###   ", // '5'
    "   ##   ", // '6'
    " ##     ", // '7'
    "  ###   ", // '8'
    "  ###   "  // '9'
};

// Function to check if the character is a valid one for ASCII art
int is_valid_char(char ch) {
    if ((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ' ') {
        return 1;
    }
    return 0;
}

// Function to generate ASCII art for a given string
void generate_ascii_art(const char *text) {
    for (int i = 0; i < ASCII_ART_HEIGHT; i++) {
        for (int j = 0; j < strlen(text); j++) {
            char ch = text[j];
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s", asciiArt[ch - 'A']);
            } else if (ch >= '0' && ch <= '9') {
                printf("%s", asciiArt[ch - '0' + 26]); // Numbers start from index 26
            } else if (ch == ' ') {
                printf("%s", asciiArt[36]); // Space character
            }
            printf("  "); // Spacing between characters
        }
        printf("\n"); // New line after each row of ASCII art
    }
}

int main() {
    char input[256];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Please enter a string (uppercase letters and numbers only):\n");
    
    // Get user input
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from input if present
    input[strcspn(input, "\n")] = 0; 

    // Validate input
    for (int i = 0; i < strlen(input); i++) {
        if (!is_valid_char(input[i])) {
            printf("Invalid character '%c' found. Please use only uppercase letters or numbers.\n", input[i]);
            return 1;
        }
    }

    // Display ASCII art
    printf("\nGenerated ASCII Art:\n");
    generate_ascii_art(input);

    return 0;
}