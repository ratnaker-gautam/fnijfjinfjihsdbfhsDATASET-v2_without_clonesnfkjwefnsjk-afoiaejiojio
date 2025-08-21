//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100
#define CHARSET_SIZE 95

// Each ASCII character pattern (5 rows to represent the character visually)
const char *ascii_art[CHARSET_SIZE][5] = {
    // Space
    {"     ", "     ", "     ", "     ", "     "},
    // '!' character
    {"  *  ", "  *  ", "  *  ", "     ", "  *  "},
    // '"' character
    {"*   *", "*   *", "     ", "     ", "     "},
    // Read more characters here...
    // 'A' character
    {"  *  ", " * * ", "*****", "*   *", "*   *"},
    // 'B' character
    {"**** ", "*   *", "**** ", "*   *", "**** "},
    // Add more patterns for all characters as needed...

    // Fill in the rest until the ASCII code for '~'
    // 'C' character
    {"  ***", " *   ", "*    ", " *   ", "  ***"},
    // Add other characters here...
};

void print_ascii_art(const char *input) {
    int len = strlen(input);
    for (int row = 0; row < 5; row++) { // 5 rows
        for (int i = 0; i < len; i++) {
            char ch = input[i];
            if (ch >= 32 && ch <= 126) {
                int index = ch - 32; // getting the index for the character
                printf("%s ", ascii_art[index][row]); // print each row
            }
            else {
                printf("     "); // space for unrecognized characters
            }
        }
        printf("\n"); // new line after each row
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to convert it to ASCII art (max %d characters):\n", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin); // Read input string
    input[strcspn(input, "\n")] = 0; // Remove newline character if exists

    printf("\nASCII Art Representation:\n");
    print_ascii_art(input); // Print ASCII art

    return 0;
}