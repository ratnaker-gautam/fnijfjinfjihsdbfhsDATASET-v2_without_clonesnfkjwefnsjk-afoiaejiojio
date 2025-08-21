//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: relaxed
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 100
#define LINE_WIDTH 6

// Define the ASCII art representations for each character
const char *ascii_art[] = {
    " A \nA A\nAAA\nA A\nA A", // A
    "BB \nB B\nB B\nBB \nB B", // B
    " C \nC  \nC  \nC  \n C ", // C
    "DD \nD D\nD D\nD D\nDD ", // D
    "EEE\nE  \nEEE\nE  \nEEE", // E
    " FFFF\nF  \nF  \nF  \nF ", // F
    " GG \nG  \nG G\nG G\n GG ", // G
    "H H\nH H\nHHH\nH H\nH H", // H
    "II\nII\nII\nII\nII", // I
    " JJ\n  J\n  J\nJ J\n JJ", // J
    "K K\nK K\nKK \nK K\nK K", // K
    "L  \nL  \nL  \nL  \nLLL", // L
    "M M\nMMM\nM M\nM M\nM M", // M
    "N N\nN N\nN N\nN N\nNNN", // N
    "OOO\nO O\nO O\nO O\nOOO", // O
    "PP \nP P\nPP \nP  \nP  ", // P
    "QQQ\nQ Q\nQ Q\nQ Q\n QQ", // Q
    "RRR\nR R\nRR \nR R\nR R", // R
    "SSS\nS  \nSSS\n  S\nSSS", // S
    "TTTT\n TT \n TT \n TT \n TT ", // T
    "UUU\nU U\nU U\nU U\nUUU", // U
    "V V\nV V\nV V\n V \n V ", // V
    "W W\nW W\nW W\nW W\nMMM", // W
    "X X\n X \n X \n X \nX X", // X
    "Y Y\n Y Y\n  Y \n  Y \n  Y", // Y
    "ZZZ\n  Z\n Z \nZ  \nZZZ ", // Z
    "   \n   \n   \n   \n   ", // Space
};

// Function to print the ASCII art for a given character
void printChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        printf("%s\n", ascii_art[c - 'A']);
    } else if (c >= 'a' && c <= 'z') {
        printf("%s\n", ascii_art[c - 'a']);
    } else if (c == ' '){
        printf("%s\n", ascii_art[26]); // using index 26 for space
    } else {
        printf("?\n"); // unknown character
    }
}

// Function to create the ASCII art output for the input string
void createAsciiArt(const char *input) {
    size_t len = strlen(input);
    for (size_t line = 0; line < 5; line++) {  // 5 lines of ASCII art per character
        for (size_t i = 0; i < len; i++) {
            char c = input[i];
            if (c >= 'A' && c <= 'Z') {
                printf("%.*s ", LINE_WIDTH, ascii_art[c - 'A'] + (line * LINE_WIDTH));
            } else if (c >= 'a' && c <= 'z') {
                printf("%.*s ", LINE_WIDTH, ascii_art[c - 'a'] + (line * LINE_WIDTH));
            } else if (c == ' '){
                printf("%.*s ", LINE_WIDTH, ascii_art[26] + (line * LINE_WIDTH)); // space case
            } else {
                printf("??? "); // unknown character, replace with '???'
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Enter text to convert to ASCII art (max %d characters): ", MAX_INPUT - 1);
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    printf("\nHere is your ASCII art:\n");
    createAsciiArt(input);

    return 0;
}