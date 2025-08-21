//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_HEIGHT 7
#define ASCII_WIDTH 5
#define MAX_INPUT_LENGTH 100

// ASCII representation of A-Z in 5x7 pattern
const char* ascii_table[26] = {
    "  #  #            ",  // A
    " ##  ##           ",  // B
    "  ##  ##          ",  // C
    " ##  ##           ",  // D
    " ######           ",  // E
    " ######           ",  // F
    "  ####            ",  // G
    " #  #  #         ",  // H
    "   ####           ",  // I
    "     ##           ",  // J
    " ##  #            ",  // K
    "  #               ",  // L
    " #    #           ",  // M
    " #    #           ",  // N
    "  ##  ##          ",  // O
    " ##  ##           ",  // P
    " ##  ##           ",  // Q
    " ##  ##           ",  // R
    "  ####            ",  // S
    "   ####           ",  // T
    " #   #            ",  // U
    " # #              ",  // V
    " #  #             ",  // W
    " #  #             ",  // X
    "   # #            ",  // Y
    "     #            "   // Z
};

// Function to convert a character to its corresponding ASCII art
void print_ascii(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        int index = ch - 'A';
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            printf("%s\n", ascii_table[index] + i * ASCII_WIDTH);
        }
    } else if (ch == ' ') {
        printf("\n\n\n\n\n\n\n");
    } else {
        printf("Character '%c' not supported!\n", ch);
    }
}

// Function to print the input string as ASCII art
void print_ascii_art(const char* input) {
    for (int i = 0; i < strlen(input); i++) {
        print_ascii(input[i]);
    }
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter a string (A-Z only): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove trailing newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Convert to uppercase for uniformity
    for (int i = 0; input[i]; i++) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            input[i] -= ('a' - 'A');
        }
    }

    printf("\nASCII Art Representation:\n");
    print_ascii_art(input);
    return 0;
}