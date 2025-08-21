//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: unmistakable
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 100
#define FONT_HEIGHT 5
#define FONT_WIDTH  6

// ASCII art representation of letters A-Z and space
const char *ASCII_ART[][FONT_HEIGHT] = {
    {"   **   ", "  *  *  ", " *    * ", "******* ", "*      *"},
    {"******  ", "*    *  ", "******  ", "*    *  ", "******  "},
    {" ****   ", "*    *  ", "*       ", "*    *  ", " ****   "},
    {"******  ", "*    *  ", "*    *  ", "*    *  ", "******  "},
    {"******* ", "*       ", "******  ", "*       ", "******* "},
    {"******  ", "*       ", "******  ", "*       ", "*       "},
    {" ****   ", "*       ", "*   *** ", "*    *  ", " ****   "},
    {"*    *  ", "*    *  ", "********", "     *  ", "    *   "},
    {"******* ", "    *   ", "   *    ", " *      ", "******* "},
    {"   **** ", "    *   ", "    *   ", " *      ", "  ****  "},
    {"*      *", "*      *", "********", "*      *", "*      *"},
    {"*      *", "*      *", "*      *", "*      *", " *    * "},
    {"*      *", "*  **   ", "**       ", " *    *  ", "  ****   "},
    {" *****  ", "     *  ", "    *   ", "   *    ", "   *    "},
    {"*      *", "*      *", " *  *   ", "  **    ", " *      "},
    {"*      *", "*      *", "*      *", "  *****  ", "      *  "},
    {"   ***  ", "      * ", "     *  ", "     *  ", "    *** "},
    {" *      ", " *      ", " *      ", " *      ", "  ***** "},
    {"*      *", "*      *", " *    * ", "   **   ", "   *    "},
    {" *    * ", " *      ", "  *     ", "   *    ", "    **  "},
    {"*      *", "*      *", "******* ", "  *     ", "  *     "},
    {"**   *  ", " *   *  ", "  * *   ", "  * *   ", "   *    "},
    {"   **   ", "  * *   ", " *   *  ", "  * *   ", "   *    "},
    {"*      *", "*      *", "*      *", "*      *", " ********"},
    {" *     *", " *     *", " *     *", " *     *", "  ***** "},
    {"*      *", "*      *", "*      *", "*      *", "*********"},
    {"*       ", "*       ", "*       ", "*       ", "   *****"},
    {"*      *", "*      *", "*      *", " *    * ", "  ***** "},
    {" *    * ", "  *   * ", "   * *  ", "    *   ", "    *   "}
};

// Function to print the ASCII art representation of a character
void printASCIIArt(char c) {
    if (c >= 'A' && c <= 'Z') {
        int index = c - 'A';
        for (int i = 0; i < FONT_HEIGHT; i++) {
            printf("%s", ASCII_ART[index][i]);
        }
    } else if (c == ' ') {
        for (int i = 0; i < FONT_HEIGHT; i++) {
            printf("%*s", FONT_WIDTH, "");
        }
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Enter a phrase (A-Z, space only): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    printf("\nASCII Art:\n\n");

    for (int i = 0; i < FONT_HEIGHT; i++) {
        for (int j = 0; j < strlen(input); j++) {
            char c = toupper(input[j]);
            printASCIIArt(c);
        }
        printf("\n");
    }

    return 0;
}