//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: lively
#include <stdio.h>
#include <string.h>

#define WIDTH 8
#define HEIGHT 7

// Array of ASCII art representations of letters A-Z and a-z
const char *asciiArt[][HEIGHT] = {
    {"   *   ", "  * *  ", " ***** ", " *   * ", " *   * ", " *   * ", "       "}, // A
    {" ***** ", " *   * ", " *   * ", " ***** ", " *   * ", " ***** ", "       "}, // B
    {"  **** ", " *    *", " *     ", " *    *", "  **** ", "       ", "       "}, // C
    {" ***** ", " *   * ", " *   * ", " *   * ", " ***** ", "       ", "       "}, // D
    {" ***** ", " *     ", " ***** ", " *     ", " ***** ", "       ", "       "}, // E
    {" ***** ", " *     ", " ***** ", " *     ", " *     ", "       ", "       "}, // F
    {"  **** ", " *    *", " *  ***", " *   * ", "  **** ", "       ", "       "}, // G
    {" *   * ", " *   * ", " ***** ", " *   * ", " *   * ", "       ", "       "}, // H
    {"  *****", "    *  ", "    *  ", "    *  ", "  *****", "       ", "       "}, // I
    {"    ***", "      *", "      *", " *   * ", "  *****", "       ", "       "}, // J
    {" *   * ", " *  *  ", " ***** ", " *  *  ", " *   * ", "       ", "       "}, // K
    {" *     ", " *     ", " *     ", " *     ", " ***** ", "       ", "       "}, // L
    {" *   * ", " ** ** ", " * * * ", " *   * ", " *   * ", "       ", "       "}, // M
    {" *   * ", " **  * ", " * * * ", " *   * ", " *   * ", "       ", "       "}, // N
    {"  **** ", " *    *", " *    *", " *    *", "  **** ", "       ", "       "}, // O
    {" ***** ", " *   * ", " *   * ", " ***** ", " *     ", "       ", "       "}, // P
    {"  **** ", " *    *", " *    *", "  **** ", "      *", "       ", "       "}, // Q
    {" ***** ", " *   * ", " *   * ", " ***** ", " *  *  ", "       ", "       "}, // R
    {"  **** ", " *    *", " *    *", " *   * ", "  **** ", "       ", "       "}, // S
    {" ***** ", "    *  ", "    *  ", "    *  ", "    *  ", "       ", "       "}, // T
    {" *   * ", " *   * ", " *   * ", " *   * ", "  *****", "       ", "       "}, // U
    {" *   * ", " *   * ", " *   * ", "  * *  ", "   *   ", "       ", "       "}, // V
    {" *   * ", " *   * ", " * * * ", " ** ** ", " *   * ", "       ", "       "}, // W
    {" *   * ", "  * *  ", "   *   ", "  * *  ", " *   * ", "       ", "       "}, // X
    {" *   * ", " *   * ", "  *****", "      *", "      *", "       ", "       "}, // Y
    {" ***** ", "      *", "      *", "      *", " ***** ", "       ", "       "}  // Z
};

// Function to display ASCII art of input string
void displayAsciiArt(const char *input) {
    for (int h = 0; h < HEIGHT; h++) {
        for (int i = 0; i < strlen(input); i++) {
            char ch = input[i];
            // Convert to upper case
            if (ch >= 'a' && ch <= 'z') {
                ch -= ('a' - 'A');
            }
            // Print ASCII art for the character
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", asciiArt[ch - 'A'][h]);
            } else {
                printf("       "); // Space for non-alphabet characters
            }
        }
        printf("\n");
    }
}

int main() {
    char input[100];

    printf("Welcome to the C ASCII Art Generator!\n");
    printf("Please enter a string (Max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    // Remove newline character
    input[strcspn(input, "\n")] = 0;

    printf("\nHere is your ASCII art:\n");
    displayAsciiArt(input);

    return 0;
}