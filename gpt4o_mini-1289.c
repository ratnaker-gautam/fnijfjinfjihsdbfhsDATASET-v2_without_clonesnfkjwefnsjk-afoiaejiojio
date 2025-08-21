//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ASCII_HEIGHT 5
#define ASCII_WIDTH 3
#define BUFFER_SIZE 100

// Define ASCII patterns for A-Z
const char *ascii_art[26][ASCII_HEIGHT] = {
    {"  A  ", " A A ", "AAAAA", "A   A", "A   A"}, // A
    {"BBBB ", "B   B", "BBBB ", "B   B", "BBBB "}, // B
    {" CCC ", "C   C", "C    ", "C   C", " CCC "}, // C
    {"DDDD ", "D   D", "D   D", "D   D", "DDDD "}, // D
    {"EEEEE", "E    ", "EEEE ", "E    ", "EEEEE"}, // E
    {"FFFFF", "F    ", "FFFF ", "F    ", "F    "}, // F
    {" GGG ", "G   G", "G  GG", "G   G", " GGG "}, // G
    {"H   H", "H   H", "HHHHH", "H   H", "H   H"}, // H
    {" III ", "  I  ", "  I  ", "  I  ", " III "}, // I
    {"    J", "    J", "    J", "J   J", " JJJ "}, // J
    {"K  KK", "K K  ", "KK   ", "K K  ", "K  KK"}, // K
    {"L    ", "L    ", "L    ", "L    ", "LLLLL"}, // L
    {"M   M", "MM MM", "M M M", "M   M", "M   M"}, // M
    {"N   N", "NN  N", "N N N", "N  NN", "N   N"}, // N
    {" OOO ", "O   O", "O   O", "O   O", " OOO "}, // O
    {"PPPP ", "P   P", "PPPP ", "P    ", "P    "}, // P
    {" QQQ ", "Q   Q", "Q  Q ", "Q   Q", " QQQ "}, // Q
    {"RRRR ", "R   R", "RRRR ", "R R  ", "R  RR"}, // R
    {"SSSSS", "S    ", " SSS ", "    S", "SSSSS"}, // S
    {"TTTTT", "  T  ", "  T  ", "  T  ", "  T  "}, // T
    {"U   U", "U   U", "U   U", "U   U", " UUU "}, // U
    {"V   V", "V   V", "V   V", " V V ", "  V  "}, // V
    {"W   W", "W   W", "W M M", "W M M", " W W "}, // W
    {"X   X", " X X ", "  X  ", " X X ", "X   X"}, // X
    {"Y   Y", " Y Y ", "  Y  ", "  Y  ", "  Y  "}, // Y
    {"ZZZZZ", "   Z ", "  Z  ", " Z   ", "ZZZZZ"}  // Z
};

// Function to convert a character to uppercase
char to_upper(char c) {
    return (c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c;
}

// Function to print ASCII art for a given character
void print_ascii_art(char c) {
    if (c < 'A' || c > 'Z') {
        return; // Ignore characters that are not A-Z
    }

    int index = c - 'A'; // Calculate index for the ASCII array
    for (int row = 0; row < ASCII_HEIGHT; ++row) {
        printf("%s", ascii_art[index][row]);
        printf("  "); // Space between characters
    }
    printf("\n");
}

int main() {
    char input[BUFFER_SIZE];

    printf("Enter text (A-Z only): ");
    fgets(input, BUFFER_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    printf("\nASCII Art Representation:\n");
    for (int row = 0; row < ASCII_HEIGHT; ++row) {
        for (int i = 0; i < strlen(input); ++i) {
            char c = to_upper(input[i]);
            if (c >= 'A' && c <= 'Z') {
                printf("%s ", ascii_art[c - 'A'][row]); // Print ASCII art for each character
            } else if (c == ' ') {
                printf("     "); // Print spaces for spaces in input
            }
        }
        printf("\n"); // Move to the next row
    }

    return 0;
}