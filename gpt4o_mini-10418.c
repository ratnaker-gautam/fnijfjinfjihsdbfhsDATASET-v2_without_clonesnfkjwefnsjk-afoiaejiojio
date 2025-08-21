//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ASCII_WIDTH 6  // Width of ASCII block for each character
#define MAX_LEN 256    // Maximum length of the input string

// Define ASCII art patterns for a subset of characters
const char *ascii_art[] = {
    "  ##   ",
    " #  #  ",
    " #  #  ",
    " ####  ",
    " #  #  ",
    " #  #  ",
    "       ",
    
    " ##### ",
    " #   # ",
    " #   # ",
    " ##### ",
    " #   # ",
    " ##### ",
    "       ",
    
    " ##### ",
    " #     ",
    " #     ",
    " #     ",
    " #     ",
    " ##### ",
    "       ",
    
    " ##### ",
    " #   # ",
    " #   # ",
    " ##### ",
    "     # ",
    "     # ",
    "       ",
    
    " #    # ",
    " #    # ",
    " #    # ",
    " ###### ",
    "      # ",
    "      # ",
    "       ",
    
    " #  ### ",
    " #  #   ",
    " #  #   ",
    " ####### ",
    "      # ",
    "     #  ",
    "       ",
    
    "  ##### ",
    " #      ",
    " #      ",
    " #   ###",
    " #    # ",
    "  ####  ",
    "       ",
    
    "   ##   ",
    "  #  #  ",
    " #    # ",
    " #    # ",
    "  #  #  ",
    "   ##   ",
    "       ",
    
    " ##### ",
    "   #   ",
    "   #   ",
    "   #   ",
    "   #   ",
    " ##### ",
    "       ",
    
    " ###### ",
    " #      ",
    " #      ",
    " #      ",
    " #      ",
    " ###### ",
    "       ",
    
    " #    # ",
    " #    # ",
    " # ## # ",
    " ##  ## ",
    " #    # ",
    " #    # ",
    "       ",
    
    " #    # ",
    " #    # ",
    " # ## # ",
    " ##  ## ",
    " #  # # ",
    " #    # ",
    "       ",
    
    " #      ",
    " #      ",
    " #      ",
    " #      ",
    " #      ",
    " ###### ",
    "       ",
    
    "   #    ",
    "   #    ",
    "   #    ",
    "   #    ",
    "   #    ",
    "   #    ",
    "       ",
    
    "   ##   ",
    "  #  #  ",
    " #    # ",
    " #    # ",
    "  #  #  ",
    "   ##   ",
    "       ",
    
    " ####### ",
    " #      ",
    " #      ",
    " #      ",
    " #      ",
    " ####### ",
    "       ",
    
    " ##  ## ",
    "  ## ## ",
    "   ##   ",
    "   ##   ",
    "   ##   ",
    "   ##   ",
    "       ",
    
    " #      ",
    " #      ",
    " #      ",
    " #      ",
    " #      ",
    " ###### ",
    "       ",
    
    "       ",
    "   ##  ",
    "   ##  ",
    "   ##  ",
    "   ##  ",
    "   ##  ",
    "   ##  ",
    
    "       ",
    "       ",
    "       ",
    "       ",
    "       ",
    "       ",
    "       "
};

// Translate input characters to their corresponding ASCII art patterns
void print_ascii_art(char *input) {
    for (int line = 0; line < 7; line++) {  // Each character has 7 lines
        for (int i = 0; input[i] != '\0'; i++) {
            if (input[i] >= 'A' && input[i] <= 'Z') {
                printf("%s ", ascii_art[input[i] - 'A'] + line * ASCII_WIDTH);
            } else if (input[i] >= 'a' && input[i] <= 'z') {
                printf("%s ", ascii_art[input[i] - 'a'] + line * ASCII_WIDTH);
            } else if (input[i] >= '0' && input[i] <= '9') {
                printf("%s ", ascii_art[input[i] - '0'] + line * ASCII_WIDTH);
            } else {
                printf("%s ", ascii_art[26]);  // Use a blank for unsupported characters
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_LEN];

    printf("Welcome to the Creative ASCII Art Generator!\n");
    printf("Enter a string (only A-Z, a-z, 0-9):\n");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline if present

    printf("\nHere is your ASCII art:\n\n");
    print_ascii_art(input);

    return 0;
}