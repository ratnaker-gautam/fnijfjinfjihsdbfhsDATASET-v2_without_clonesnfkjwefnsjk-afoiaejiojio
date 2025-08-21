//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 100
#define FONT_HEIGHT 5

// ASCII Font representation (Uppercase A-Z)
const char *font[][FONT_HEIGHT] = {
    {"  A  ", " A A ", "AAAAA", "A   A", "A   A"},
    {"BBBBB", "B   B", "BBBBB", "B   B", "BBBBB"},
    {" CCC ", "C   C", "C    ", "C   C", " CCC "},
    {"DDDD ", "D   D", "D   D", "D   D", "DDDD "},
    {"EEEEE", "E    ", "EEEEE", "E    ", "EEEEE"},
    {"FFFFF", "F    ", "FFFF ", "F    ", "F    "},
    {" GGG ", "G   G", "G  GG", "G   G", " GGG "},
    {"H   H", "H   H", "HHHHH", "H   H", "H   H"},
    {" III ", "  I  ", "  I  ", "  I  ", " III "},
    {" JJJ ", "   J ", "   J ", "J  J ", " JJ  "},
    {"KKKKK", "K  K ", "KKKK ", "K  K ", "K   K"},
    {"L    ", "L    ", "L    ", "L    ", "LLLLL"},
    {"MMMMM", "M   M", "M M M", "M   M", "M   M"},
    {" N   N", "NN  N", "N N N", "N  NN", "N   N"},
    {" OOO ", "O   O", "O   O", "O   O", " OOO "},
    {"PPPP ", "P   P", "PPPP ", "P    ", "P    "},
    {" QQQ ", "Q   Q", "Q   Q", " QQQ ", "   QQ"},
    {"RRRRR", "R   R", "RRRR ", "R R  ", "R  R "},
    {" SSS ", "S   S", " SSS ", "    S", " SSS "},
    {"TTTTT", "  T  ", "  T  ", "  T  ", "  T  "},
    {"U   U", "U   U", "U   U", "U   U", " UUU "},
    {" V   V", " V V ", "  V  ", "  V  ", "  V  "},
    {"W   W", "W   W", "W W W", "WW WW", "W   W"},
    {"X   X", " X X ", "  X  ", " X X ", "X   X"},
    {"Y   Y", " Y Y ", "  Y  ", "  Y  ", "  Y  "},
    {" ZZZZ", "    Z", "   Z ", "  Z  ", "ZZZZ "}
};

// Function to get the index of a character
int charToIndex(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';  // Uppercase letters
    } else if (c == ' ') {
        return -1;  // Space
    } else {
        return -1;  // Other characters (unsupported)
    }
}

// Function to print ascii art from text
void printAsciiArt(const char *text) {
    for (int row = 0; row < FONT_HEIGHT; row++) {
        for (int i = 0; text[i] != '\0'; i++) {
            int index = charToIndex(text[i]);
            if (index >= 0) {
                printf("%s ", font[index][row]);
            } else if (index == -1) {
                printf("      ");  // Space representation
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_TEXT_LENGTH];

    printf("Enter text to convert to ASCII art (uppercase letters only): ");
    fgets(input, MAX_TEXT_LENGTH, stdin);

    // Remove new line character from input
    input[strcspn(input, "\n")] = '\0';

    // Validate input (only uppercase letters and spaces)
    for (int i = 0; i < strlen(input); i++) {
        if (!((input[i] >= 'A' && input[i] <= 'Z') || input[i] == ' ')) {
            printf("Invalid character detected! Please use only uppercase letters A-Z and spaces.\n");
            return 1;
        }
    }

    // Print ASCII art
    printAsciiArt(input);
    return 0;
}