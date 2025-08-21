//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100
#define MAX_HEIGHT 7

const char *ascii_patterns[10][MAX_HEIGHT] = {
    // ASCII Patterns for digits 0-9
    { "  ###  ", " #   # ", " #   # ", " #   # ", " #   # ", " #   # ", "  ###  " }, // 0
    { "  #  ", " ##  ", "  #  ", "  #  ", "  #  ", "  #  ", " ### " }, // 1
    { " ###  ", "#   # ", "    # ", "   #  ", "  #   ", " #    ", " ##### " }, // 2
    { " ###  ", "#   # ", "    # ", "  ##  ", "    # ", "#   # ", " ###  " }, // 3
    { "   #  ", "  ##  ", " # #  ", " ##### ", "   #  ", "   #  ", "   #  " }, // 4
    { " ###  ", "#     ", " ##### ", "    # ", "    # ", "#   # ", " ###  " }, // 5
    { " ###  ", "#     ", " ##### ", "#   # ", "#   # ", "#   # ", " ###  " }, // 6
    { " ##### ", "    # ", "   #  ", "  #   ", " #    ", " #    ", " #    " }, // 7
    { " ###  ", "#   # ", "#   # ", " ###  ", "#   # ", "#   # ", " ###  " }, // 8
    { " ###  ", "#   # ", "#   # ", " ####  ", "    # ", "#   # ", " ###  " }  // 9
};

void print_art(const char *input) {
    size_t length = strlen(input);
    char character;
    for (int row = 0; row < MAX_HEIGHT; row++) {
        for (size_t i = 0; i < length; i++) {
            character = input[i];
            if (character >= '0' && character <= '9') {
                printf("%s ", ascii_patterns[character - '0'][row]);
            } else if (character == ' ') {
                printf("       "); // Space pattern
            } else {
                printf("   ??   "); // Unknown character pattern
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a string (digits only): ");
    fgets(input, sizeof(input), stdin);

    // Remove trailing newline character if it exists
    input[strcspn(input, "\n")] = 0;

    printf("\nHere's your ASCII art representation:\n");
    print_art(input);
    return 0;
}