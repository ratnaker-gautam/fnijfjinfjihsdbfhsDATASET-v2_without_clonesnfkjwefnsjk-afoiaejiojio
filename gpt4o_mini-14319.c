//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define ASCII patterns for each character we can represent.
const char *ascii_art[26] = {
    "  ##   \n #  #  \n #  #  \n ####  \n #  #  \n #  #  \n       ", // A
    " ###   \n #  #  \n ###   \n #  #  \n ###   \n       \n       ", // B
    "  ##   \n #  #  \n #     \n #  #  \n  ##   \n       \n       ", // C
    " ###   \n #  #  \n #  #  \n #  #  \n ###   \n       \n       ", // D
    " ####  \n #     \n ###   \n #     \n ####  \n       \n       ", // E
    " ####  \n #     \n ###   \n #     \n #     \n       \n       ", // F
    "  ##   \n #     \n #  ## \n #  #  \n  ###  \n       \n       ", // G
    " #  #  \n #  #  \n ####  \n #  #  \n #  #  \n       \n       ", // H
    "  ###  \n   #   \n   #   \n   #   \n  ###  \n       \n       ", // I
    "   ##  \n    #  \n    #  \n #  #  \n  ##   \n       \n       ", // J
    " #  #  \n # #   \n ##    \n # #   \n #  #  \n       \n       ", // K
    " #     \n #     \n #     \n #     \n ####  \n       \n       ", // L
    " #   # \n ## ## \n # # # \n #   # \n #   # \n       \n       ", // M
    " #   # \n ##  # \n # # # \n #  ## \n #   # \n       \n       ", // N
    "  ##   \n #  #  \n #  #  \n #  #  \n  ##   \n       \n       ", // O
    " ###   \n #  #  \n ###   \n #     \n #     \n       \n       ", // P
    "  ##   \n #  #  \n #  #  \n #  #  \n  ###  \n    #  \n     # ", // Q
    " ###   \n #  #  \n ###   \n # #   \n #  #  \n       \n       ", // R
    "  ###  \n #     \n  ##   \n    #  \n  ###  \n       \n       ", // S
    " ##### \n   #   \n   #   \n   #   \n   #   \n       \n       ", // T
    " #  #  \n #  #  \n #  #  \n #  #  \n  ##   \n       \n       ", // U
    " #   # \n #   # \n #   # \n  # #  \n   #   \n       \n       ", // V
    " #   # \n #   # \n # # # \n ## ## \n #   # \n       \n       ", // W
    " #   # \n  # #  \n   #   \n  # #  \n #   # \n       \n       ", // X
    " #   # \n  # #  \n   #   \n   #   \n   #   \n       \n       ", // Y
    " ##### \n    #  \n   #   \n  #    \n ##### \n       \n       "  // Z
};

// Function to convert a character to its corresponding ASCII pattern
const char* get_ascii_art(char c) {
    if (c >= 'A' && c <= 'Z') { // Handle uppercase letters
        return ascii_art[c - 'A'];
    } else if (c >= 'a' && c <= 'z') { // Lowercase letters (convert to uppercase)
        return ascii_art[c - 'a'];
    } else if (c == ' ') { // Handle space
        return "\n\n\n\n\n\n\n"; // Return empty space for spacing
    }
    return NULL; // If the character is not found
}

// Function to display ASCII art for the input text
void display_ascii_art(const char* text) {
    int i = 0;
    while (text[i] != '\0') {
        const char* art = get_ascii_art(text[i]);
        if (art != NULL) {
            printf("%s", art);
        } else {
            printf("\n"); // Print a newline for unsupported characters
        }
        i++;
    }
}

int main() {
    char input[256];

    // Welcome message
    printf("Welcome to the Text to ASCII Art Generator!\n");
    printf("Please enter your text (up to 255 characters):\n");

    // Input text from the user
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input (if present)
    input[strcspn(input, "\n")] = 0;

    // Display the ASCII art
    printf("\nHere is your ASCII art:\n");
    display_ascii_art(input);

    return 0;
}