//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_ASCII_WIDTH 6
#define MAX_ASCII_HEIGHT 7

// Define ASCII art representations for uppercase letters and space
const char *asciiArt[36][MAX_ASCII_HEIGHT] = {
    // A-Z
    {"  A  ", " A A ", "AAAAA", "A   A", "A   A", "     ", "     "},
    {"BBBB ", "B   B", "BBBB ", "B   B", "BBBB ", "     ", "     "},
    {" CCC ", "C    ", "C    ", "C    ", " CCC ", "     ", "     "},
    {"DDDD ", "D   D", "D   D", "D   D", "DDDD ", "     ", "     "},
    {"EEEE ", "E    ", "EEEE ", "E    ", "EEEE ", "     ", "     "},
    {"FFFF ", "F    ", "FFFF ", "F    ", "F    ", "     ", "     "},
    {" GGG ", "G    ", "G  GG", "G   G", " GGG ", "     ", "     "},
    {"H   H", "H   H", "HHHHH", "H   H", "H   H", "     ", "     "},
    {" I I ", " I I ", " I I ", " I I ", " I I ", "     ", "     "},
    {"JJJJJ", "   J ", "   J ", "   J ", "JJJJ ", "     ", "     "},
    {"K   K", "K  K ", "KK  K", "K   K", "K    ", "     ", "     "},
    {"L    ", "L    ", "L    ", "L    ", "LLLL ", "     ", "     "},
    {" M   M", "MM MM", "M M M", "M   M", "M   M", "     ", "     "},
    {"N   N", "NN  N", "N N N", "N  NN", "N   N", "     ", "     "},
    {" OOO ", "O   O", "O   O", "O   O", " OOO ", "     ", "     "},
    {"PPPP ", "P   P", "PPPP ", "P    ", "P    ", "     ", "     "},
    {" QQQ ", "Q   Q", "Q   Q", "Q  Q ", " QQQ ", "     ", "     "},
    {"RRRR ", "R   R", "RRRR ", "R R  ", "R  R ", "     ", "     "},
    {" SSSS", "S    ", " SSSS", "    S", "SSSS ", "     ", "     "},
    {" TTTT", "  TT ", "  TT ", "  TT ", "  TT ", "     ", "     "},
    {"U   U", "U   U", "U   U", "U   U", " UUU ", "     ", "     "},
    {" V   V", " V V ", "  V  ", "  V  ", "  V  ", "     ", "     "},
    {" W   W", "W   W", "W W W", "WW WW", "W   W", "     ", "     "},
    {"X   X", " X X ", "  X  ", " X X ", "X   X", "     ", "     "},
    {"Y   Y", " Y Y ", "  Y  ", "  Y  ", "  Y  ", "     ", "     "},
    {"ZZZZZ", "   Z ", "  Z  ", " Z   ", "ZZZZZ", "     ", "     "},

    // Space
    {"     ", "     ", "     ", "     ", "     ", "     ", "     "},
};

void printAsciiArt(char *input) {
    for (int i = 0; i < MAX_ASCII_HEIGHT; i++) {
        for (int j = 0; input[j] != '\0'; j++) {
            char c = input[j];
            // Checking if character is between 'A' and 'Z'
            if (c >= 'A' && c <= 'Z') {
                printf("%s ", asciiArt[c - 'A'][i]);
            }
            // Checking if character is between '0' and '9'
            else if (c >= '0' && c <= '9') {
                printf("%s ", asciiArt[c - '0' + 26][i]);
            }
            // Space handling
            else {
                printf("%s ", asciiArt[26][i]);
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    // Welcoming the user
    printf("🎉 Welcome to the C Text to ASCII Art Generator! 🎉\n");
    printf("Please enter your text (max 100 characters):\n");

    // Getting input from user
    fgets(input, MAX_INPUT_SIZE, stdin);
    // Removing new line character
    input[strcspn(input, "\n")] = 0;

    // Displaying ASCII Art
    printf("\nHere's your ASCII Art:\n");
    printAsciiArt(input);

    // Ending message
    printf("\nThank you for using the ASCII Art Generator! 😊\n");
    return 0;
}