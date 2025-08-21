//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: synchronous
#include <stdio.h>
#include <string.h>

// Define ASCII art patterns for characters A to Z and space
const char* asciiArt[] = {
    "  A  \n A A \nAAAAA\nA   A\nA   A\n", // A
    "BBBBB\nB   B\nBBBBB\nB   B\nBBBBB\n", // B
    " CCC \nC   C\nC    \nC   C\n CCC \n", // C
    "DDDD \nD   D\nD   D\nD   D\nDDDD \n", // D
    "EEEEE\nE    \nEEEEE\nE    \nEEEEE\n", // E
    "FFFFF\nF    \nFFFFF\nF    \nF    \n", // F
    " GGG \nG   G\nG  GG\nG   G\n GGG \n", // G
    "H   H\nH   H\nHHHHH\nH   H\nH   H\n", // H
    "IIIII\n  I  \n  I  \n  I  \nIIIII\n", // I
    "JJJJJ\n   J \n   J \nJ  J \n JJ  \n", // J
    "K   K\nK  K \nKK   \nK  K \nK   K\n", // K
    "L    \nL    \nL    \nL    \nLLLLL\n", // L
    "M   M\nMM MM\nM M M\nM   M\nM   M\n", // M
    "N   N\nNN  N\nN N N\nN  NN\nN   N\n", // N
    " OOO \nO   O\nO   O\nO   O\n OOO \n", // O
    "PPPP \nP   P\nPPPP \nP    \nP    \n", // P
    " QQQ \nQ   Q\n QQQ \n   Q \n QQQ \n", // Q
    "RRRR \nR   R\nRRRR \nR   R\nR   R\n", // R
    " SSS \nS    \n SSS \n    S\n SSS \n", // S
    "TTTTT\n  T  \n  T  \n  T  \n  T  \n", // T
    "U   U\nU   U\nU   U\nU   U\n UUU \n", // U
    "V   V\nV   V\nV   V\n V V \n  V  \n", // V
    "W   W\nW   W\nW W W\nWW WW\nW   W\n", // W
    "X   X\n X X \n  X  \n X X \nX   X\n", // X
    "Y   Y\n Y Y \n  Y  \n  Y  \n  Y  \n", // Y
    "ZZZZZ\n    Z\n   Z \n  Z  \nZZZZZ\n", // Z
    "\n", // Space
};

void printAsciiArt(char input[]) {
    // Loop through each character in the input
    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        int index;
        if (c >= 'A' && c <= 'Z') {
            index = c - 'A';
        } else if (c >= 'a' && c <= 'z') {
            index = c - 'a'; // Treat lowercase the same as uppercase
        } else if (c == ' ') {
            index = 26; // Index for space
        } else {
            continue; // Ignore non-alphabetical characters
        }

        // Print the respective ASCII art for the character
        printf("%s", asciiArt[index]);
    }
}

int main() {
    char input[100];

    printf("Enter text (A-Z, a-z): \n");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    printAsciiArt(input);

    return 0;
}