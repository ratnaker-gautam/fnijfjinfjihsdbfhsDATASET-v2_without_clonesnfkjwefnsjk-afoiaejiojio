//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: mathematical
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 100
#define CHAR_HEIGHT 5
#define CHAR_WIDTH 4

// Function prototypes
void printChar(char c);
void printArt(char input[]);

const char *asciiArt[26][CHAR_HEIGHT] = {
    {"  A  ", " A A ", "AAAAA", "A   A", "A   A"}, // A
    {"BBBB ", "B   B", "BBBB ", "B   B", "BBBB "}, // B
    {" CCC ", "C   C", "C    ", "C   C", " CCC "}, // C
    {"DDD  ", "D   D", "D   D", "D   D", "DDD  "}, // D
    {"EEEEE", "E    ", "EEEEE", "E    ", "EEEEE"}, // E
    {"FFFFF", "F    ", "FFFFF", "F    ", "F    "}, // F
    {" GGG ", "G   G", "G  GG", "G   G", " GGG "}, // G
    {"H   H", "H   H", "HHHHH", "H   H", "H   H"}, // H
    {" II  ", " I I ", " I I ", " I I ", " III "}, // I
    {"   J ", "   J ", "   J ", "J  J ", " JJ  "}, // J
    {"K   K", "K  K ", "KK   ", "K  K ", "K   K"}, // K
    {"L    ", "L    ", "L    ", "L    ", "LLLLL"}, // L
    {"M   M", "MM MM", "M M M", "M   M", "M   M"}, // M
    {"N   N", "N N N", "N  NN", "N   N", "N   N"}, // N
    {" OOO ", "O   O", "O   O", "O   O", " OOO "}, // O
    {"PPPP ", "P   P", "PPPP ", "P    ", "P    "}, // P
    {" QQQ ", "Q   Q", "Q  Q ", "Q   Q", " QQQ "}, // Q
    {"RRRR ", "R   R", "RRRR ", "R R  ", "R  R "}, // R
    {" SSS ", "S   S", " SSS ", "    S", " SSS "}, // S
    {"TTTTT", "  T  ", "  T  ", "  T  ", "  T  "}, // T
    {"U   U", "U   U", "U   U", "U   U", " UUU "}, // U
    {"V   V", "V   V", "V   V", " V V ", "  V  "}, // V
    {"W   W", "W   W", "W W W", "WW WW", "W   W"}, // W
    {"X   X", " X X ", "  X  ", " X X ", "X   X"}, // X
    {"Y   Y", " Y Y ", "  Y  ", "  Y  ", "  Y  "}, // Y
    {"ZZZZZ", "   Z ", "  Z  ", " Z   ", "ZZZZZ"}, // Z
};

int main() {
    char input[MAX_INPUT];

    printf("Enter a string (A-Z, a-z): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    printf("\nASCII Art Representation:\n");
    printArt(input);

    return 0;
}

void printArt(char input[]) {
    for (int line = 0; line < CHAR_HEIGHT; line++) {
        for (int i = 0; i < strlen(input); i++) {
            char ch = input[i];
            if (ch >= 'A' && ch <= 'Z') {
                printChar(ch);
            } else if (ch >= 'a' && ch <= 'z') {
                printChar(ch - 'a' + 'A'); // Convert to uppercase
            } else {
                printf("     "); // Placeholder for unsupported characters
            }
        }
        printf("\n");
    }
}

void printChar(char c) {
    if (c < 'A' || c > 'Z') {
        return; // Invalid input, skip
    }
    int index = c - 'A';
    for (int line = 0; line < CHAR_HEIGHT; line++) {
        printf("%s", asciiArt[index][line]);
    }
}