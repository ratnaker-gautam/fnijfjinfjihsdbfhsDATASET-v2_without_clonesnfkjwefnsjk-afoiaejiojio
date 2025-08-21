//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_HEIGHT 7
#define ASCII_WIDTH 5

// Define the ASCII character bitmaps
const char ascii_table[95][ASCII_HEIGHT] = {
    // Space character (ASCII 32)
    {0, 0, 0, 0, 0, 0, 0},
    // Exclamation mark (ASCII 33)
    {1, 1, 1, 0, 1, 1, 0},
    // Quotation mark (ASCII 34)
    {1, 1, 0, 1, 1, 0, 0},
    // Hash sign (ASCII 35)
    {1, 1, 1, 1, 1, 0, 1},
    // Dollar sign (ASCII 36)
    {0, 1, 1, 0, 1, 1, 1},
    // Percent sign (ASCII 37)
    {1, 1, 0, 0, 1, 1, 0},
    // Ampersand (ASCII 38)
    {0, 1, 1, 1, 1, 0, 1},
    // Apostrophe (ASCII 39)
    {1, 1, 0, 0, 0, 0, 0},
    // Parentheses (ASCII 40)
    {0, 1, 1, 1, 1, 0, 0},
    // Closing parenthesis (ASCII 41)
    {0, 0, 1, 1, 1, 1, 0},
    // Asterisk (ASCII 42)
    {1, 1, 1, 0, 1, 1, 1},
    // Plus sign (ASCII 43)
    {0, 0, 1, 1, 1, 0, 0},
    // Comma (ASCII 44)
    {0, 0, 0, 1, 1, 0, 0},
    // Hyphen (ASCII 45)
    {0, 0, 1, 1, 0, 0, 0},
    // Period (ASCII 46)
    {0, 0, 0, 1, 0, 0, 0},
    // Forward slash (ASCII 47)
    {0, 0, 0, 1, 1, 1, 0},
    // Numbers (ASCII 48 to 57)
    {1, 1, 1, 1, 0, 1, 1}, {1, 0, 1, 1, 1, 0, 0}, {1, 1, 1, 0, 1, 1, 1}, 
    {1, 1, 1, 0, 0, 1, 1}, {0, 1, 1, 1, 0, 1, 1}, {1, 1, 0, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 0, 1}, {1, 0, 0, 1, 0, 0, 0}, {1, 1, 1, 1, 0, 1, 1}, 
    {1, 1, 1, 1, 0, 1, 1}, 
    // Colons and other symbols continue similarly
};

// Function to print the ASCII representation of a character
void print_ascii_char(char ch) {
    if (ch < ' ' || ch > '~') {
        return; // Skip characters outside the printable range
    }
    int index = ch - ' ';
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int col = 0; col < ASCII_WIDTH; col++) {
            if (ascii_table[index][row] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to print the ASCII representation of a string
void print_ascii_string(const char *str) {
    while (*str) {
        print_ascii_char(*str);
        str++;
        printf("\n"); // Add space between characters
    }
}

int main() {
    char input[256];
    
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a string to convert to ASCII art (max 255 characters):\n");
    
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    printf("Generating ASCII Art:\n");
    print_ascii_string(input);
    
    return 0;
}