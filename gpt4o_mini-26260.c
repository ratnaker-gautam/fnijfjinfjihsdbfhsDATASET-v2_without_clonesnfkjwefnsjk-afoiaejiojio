//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define ALPHABET_SIZE 26
#define ART_HEIGHT 5

const char* asciiArt[ALPHABET_SIZE][ART_HEIGHT] = {
    {"  A  ", " A A ", "AAAAA", "A   A", "A   A"}, // A
    {"BBBB ", "B   B", "BBBB ", "B   B", "BBBB "}, // B
    {" CCCC", "C    ", "C    ", "C    ", " CCCC"}, // C
    {"DDDD ", "D   D", "D   D", "D   D", "DDDD "}, // D
    {"EEEE ", "E    ", "EEEE ", "E    ", "EEEE "}, // E
    {"FFFF ", "F    ", "FFFF ", "F    ", "F    "}, // F
    {" GGG ", "G    ", "G  GG", "G   G", " GGG "}, // G
    {"H   H", "H   H", "HHHHH", "H   H", "H   H"}, // H
    {"IIII ", "  I  ", "  I  ", "  I  ", "IIII "}, // I
    {"   JJ", "   J ", "   J ", "J  J ", " JJ  "}, // J
    {"K   K", "K  K ", "KK   ", "K  K ", "K   K"}, // K
    {"L    ", "L    ", "L    ", "L    ", "LLLLL"}, // L
    {"M   M", "MM MM", "M M M", "M   M", "M   M"}, // M
    {"N   N", "N N N", "N  NN", "N   N", "N   N"}, // N
    {" OOO ", "O   O", "O   O", "O   O", " OOO "}, // O
    {"PPPP ", "P   P", "PPPP ", "P    ", "P    "}, // P
    {" QQQ ", "Q   Q", "Q   Q", " QQQ ", "   QQ"}, // Q
    {"RRRR ", "R   R", "RRRR ", "R R  ", "R  RR"}, // R
    {" SSSS", "S    ", " SSSS", "    S", " SSS "}, // S
    {"TTTTT", "  T  ", "  T  ", "  T  ", "  T  "}, // T
    {"U   U", "U   U", "U   U", "U   U", " UUU "}, // U
    {"V   V", "V   V", "V   V", " V V ", "  V  "}, // V
    {"W   W", "W   W", "W M M", "WM WM", "W   W"}, // W
    {"X   X", " X X ", "  X  ", " X X ", "X   X"}, // X
    {"Y   Y", " Y Y ", "  Y  ", "  Y  ", "  Y  "}, // Y
    {"ZZZZZ", "   Z ", "  Z  ", " Z   ", "ZZZZZ"}, // Z
};

void convertToAsciiArt(char *input) {
    for (int row = 0; row < ART_HEIGHT; row++) {
        for (int i = 0; input[i] != '\0'; i++) {
            char currentChar = input[i];
            if (currentChar >= 'A' && currentChar <= 'Z') {
                printf("%s ", asciiArt[currentChar - 'A'][row]);
            } else if (currentChar >= 'a' && currentChar <= 'z') {
                printf("%s ", asciiArt[currentChar - 'a'][row]);
            } else if (currentChar == ' ') {
                printf("      "); // Space as blank
            } else {
                printf("????? "); // Unknown characters are represented as question marks
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];
    printf("Enter the text to convert to ASCII art (Uppercase please): ");
    fgets(input, MAX_INPUT, stdin);

    // To remove trailing newline character from fgets input
    size_t len = strlen(input);
    if (len > 0 && input[len-1] == '\n') {
        input[len-1] = '\0';
    }

    printf("\nASCII Art Representation:\n");
    convertToAsciiArt(input);
    return 0;
}