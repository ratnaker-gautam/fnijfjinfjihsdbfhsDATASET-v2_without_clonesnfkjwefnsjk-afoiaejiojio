//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void drawFrame();
void drawBanner(const char* text);
void textToASCII(const char* text);
void toUpperCase(char* text);
int getLetterValue(char ch);
void printASCIIArt(int letterValue);

// The enchanted main function to bring forth the ASCII art
int main() {
    char input[256];

    // The royal decree for the user input
    drawFrame();
    printf("Hark! Enter the text to be transformed into ASCII art:\n");
    
    fgets(input, sizeof(input), stdin);
    
    // Removing the trailing newline character from the input
    input[strcspn(input, "\n")] = 0;

    drawBanner(input);
    textToASCII(input);

    return 0;
}

// Function to draw the mystical frame
void drawFrame() {
    printf("\n");
    printf("*****************************************\n");
    printf("*        Welcome to the ASCII Forge     *\n");
    printf("*****************************************\n\n");
}

// Function to announce the text
void drawBanner(const char* text) {
    printf("In this grand hall, your words shall shine:\n");
    printf("------------------------------------------\n");
    printf("                >>> %s <<<               \n", text);
    printf("------------------------------------------\n");
}

// Function to convert text to ASCII art representation
void textToASCII(const char* text) {
    char upperText[256];
    strcpy(upperText, text);
    toUpperCase(upperText);

    printf("Behold the ASCII transformation below:\n");
    for (int i = 0; i < strlen(upperText); i++) {
        int letterValue = getLetterValue(upperText[i]);
        if (letterValue > 0) {
            printASCIIArt(letterValue);
        } else {
            printf("   \n"); // Space for non-alphabet characters
        }
    }
}

// Function to convert string to uppercase
void toUpperCase(char* text) {
    for (int i = 0; text[i]; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = text[i] - 'a' + 'A';
        }
    }
}

// Function to get the alphabet value from a letter
int getLetterValue(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return ch - 'A' + 1; // A=1, B=2, ..., Z=26
    }
    return -1; // Not a letter
}

// Function to print the ASCII Art based on the letter value
void printASCIIArt(int letterValue) {
    switch (letterValue) {
        case 1: printf("    A   \n   A A  \n  AAAAA \n A     A\n"); break; // A
        case 2: printf("  B    B\n  BBBBB \n  B    B\n  BBBBB \n"); break; // B
        case 3: printf("   CCCCC\n  C     \n  C     \n   CCCCC\n"); break; // C
        case 4: printf("  D    D\n  D    D\n  DDDDD \n"); break; // D
        case 5: printf("  EEEEE\n  E    \n  EEEEE\n"); break; // E
        case 6: printf("  FFFFF\n  F    \n  F    \n"); break; // F
        case 7: printf("   GGGG\n  G    \n   GGGG\n"); break; // G
        case 8: printf(" H    H\n HHHHHH\n H    H\n"); break; // H
        case 9: printf("   I   \n   I   \n   I   \n"); break; // I
        case 10: printf(" JJJJ \n  JJ  \n  JJ  \n"); break; // J
        case 11: printf(" K    K\n K  KK \n K   K\n"); break; // K
        case 12: printf(" L    L\n L    L\n LLLLL\n"); break; // L
        case 13: printf("M     M\n MMMMMM\n M     M\n"); break; // M
        case 14: printf(" N     N\n NNNNNNN\n N     N\n"); break; // N
        case 15: printf("   OOOO\n O    O\n O    O\n   OOOO\n"); break; // O
        case 16: printf("   P   \n  PPPP \n  P    \n"); break; // P
        case 17: printf("  Q    Q\n Q  Q  \n QQQQQ \n"); break; // Q
        case 18: printf(" RRRRRR\n R    R\n RRRRRR\n"); break; // R
        case 19: printf("   SSSS\n  S    \n   SSSS\n"); break; // S
        case 20: printf("TTTTTTT\n    T  \n    T  \n"); break; // T
        case 21: printf("U     U\nU     U\nU     U\n"); break; // U
        case 22: printf(" V     V\nV     V\n VVVVV\n"); break; // V
        case 23: printf("W     W\nWWW WWW\nW     W\n"); break; // W
        case 24: printf("X     X\n X   X\n  X X \n"); break; // X
        case 25: printf(" YYY Y\n   Y  Y\n   Y  \n"); break; // Y
        case 26: printf("ZZZZZZ\n    Z \n   Z  \n"); break; // Z
        default: break; // Ignore non-alphabet characters
    }
}