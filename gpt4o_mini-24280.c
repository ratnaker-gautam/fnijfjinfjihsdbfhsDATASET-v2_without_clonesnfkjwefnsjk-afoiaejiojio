//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100
#define ASCII_HEIGHT 7
#define ASCII_WIDTH 5

const char *ascii_fonts[26][ASCII_HEIGHT] = {
    {"  ***  ", " *   * ", " *   * ", " ***** ", " *   * ", " *   * ", " *   * "}, // A
    {" ***** ", " *   * ", " *   * ", " ***** ", " *   * ", " *   * ", " ***** "}, // B
    {"  **** ", " *     ", " *     ", " *     ", " *     ", " *     ", "  **** "}, // C
    {" ***** ", " *   * ", " *   * ", " *   * ", " *   * ", " *   * ", " ***** "}, // D
    {" ***** ", " *     ", " ***** ", " *     ", " *     ", " *     ", " ***** "}, // E
    {" ***** ", " *     ", " ***** ", " *     ", " *     ", " *     ", " *     "}, // F
    {"  **** ", " *     ", " * *** ", " *   * ", " *   * ", " *   * ", "  **** "}, // G
    {" *   * ", " *   * ", " *   * ", " ***** ", " *   * ", " *   * ", " *   * "}, // H
    {"  ***  ", "   *   ", "   *   ", "   *   ", "   *   ", "   *   ", "  ***  "}, // I
    {"    ***", "     * ", "     * ", "     * ", " *   * ", "  * *  ", "   *   "}, // J
    {" *   * ", " *  *  ", " * *   ", " **    ", " * *   ", " *  *  ", " *   * "}, // K
    {" *     ", " *     ", " *     ", " *     ", " *     ", " *     ", " ***** "}, // L
    {" *   * ", " ** ** ", " * * * ", " *   * ", " *   * ", " *   * ", " *   * "}, // M
    {" *   * ", " **  * ", " * * * ", " *   * ", " *   * ", " *   * ", " *   * "}, // N
    {"  ***  ", " *   * ", " *   * ", " *   * ", " *   * ", " *   * ", "  ***  "}, // O
    {" ***** ", " *   * ", " *   * ", " ***** ", " *     ", " *     ", " *     "}, // P
    {"  **** ", " *   * ", " *   * ", " *   * ", " *  *  ", " *   * ", "  **** "}, // Q
    {" ***** ", " *   * ", " *   * ", " ***** ", " *  *  ", " *   * ", " *    "}, // R
    {"  **** ", " *     ", " *     ", "  **** ", "     * ", "     * ", "  **** "}, // S
    {" ***** ", "   *   ", "   *   ", "   *   ", "   *   ", "   *   ", "   *   "}, // T
    {" *   * ", " *   * ", " *   * ", " *   * ", " *   * ", " *   * ", "  ***  "}, // U
    {" *   * ", " *   * ", " *   * ", "  * *  ", "   *   ", "   *   ", "   *   "}, // V
    {" *   * ", " *   * ", " * * * ", " ** ** ", " *   * ", " *   * ", " *   * "}, // W
    {" *   * ", " *   * ", "  * *  ", "   *   ", "  * *  ", " *   * ", " *   * "}, // X
    {" *   * ", " *   * ", "  * *  ", "   *   ", "   *   ", "   *   ", "   *   "}, // Y
    {" ***** ", "     * ", "    *  ", "   *   ", "  *    ", " *     ", " ***** "}  // Z
};

void generateAsciiArt(char *text) {
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; i < strlen(text); i++) {
            char ch = toupper(text[i]);
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", ascii_fonts[ch - 'A'][row]);
            } else if (ch == ' ') {
                printf("      "); // Just space for the space character
            } else {
                printf("      "); // Spaces for unsupported characters
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Enter text to convert to ASCII Art (max 100 characters):\n");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    printf("\nASCII Art:\n");
    generateAsciiArt(input);

    return 0;
}