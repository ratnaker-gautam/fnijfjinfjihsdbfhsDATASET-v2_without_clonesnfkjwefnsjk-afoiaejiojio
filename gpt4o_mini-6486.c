//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void printAsciiArt(char *text);
void drawLetter(char letter);

// The main function that runs the ASCII art generator
int main() {
    char input[100];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter some text (up to 99 characters) to see it in style: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    // User's input length validation
    if (strlen(input) == 0) {
        printf("Oops! You entered an empty text. Please try again!\n");
        return 1;
    }

    printf("\nHere is your ASCII art:\n");
    printAsciiArt(input);

    return 0;
}

// Function to print the ASCII art for each character in the input text
void printAsciiArt(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        drawLetter(text[i]);
        printf("\n"); // New line after each letter
    }
}

// Function to draw ASCII representation of each letter
void drawLetter(char letter) {
    letter = tolower(letter); // Convert to lowercase for easier handling

    switch (letter) {
        case 'a':
            printf("   A   \n");
            printf("  A A  \n");
            printf(" AAAAA \n");
            printf("A     A\n");
            break;
        case 'b':
            printf("BBBBB \n");
            printf("B    B\n");
            printf("BBBBB \n");
            printf("B    B\n");
            break;
        case 'c':
            printf(" CCCCC \n");
            printf("C     C\n");
            printf("C      \n");
            printf(" CCCCC \n");
            break;
        case 'd':
            printf("DDDDD \n");
            printf("D    D\n");
            printf("D    D\n");
            printf("DDDDD \n");
            break;
        case 'e':
            printf("EEEEE \n");
            printf("E     \n");
            printf("EEEEE \n");
            printf("E     \n");
            break;
        case 'f':
            printf("FFFFFF \n");
            printf("F     \n");
            printf("FFFFFF \n");
            printf("F     \n");
            break;
        case 'g':
            printf(" GGGGG \n");
            printf("G      \n");
            printf("G  GG  \n");
            printf(" GGGGG \n");
            break;
        case 'h':
            printf("H    H \n");
            printf("HHHHHH \n");
            printf("H    H \n");
            printf("H    H \n");
            break;
        case 'i':
            printf("IIIII  \n");
            printf("  I    \n");
            printf("  I    \n");
            printf("IIIII  \n");
            break;
        case 'j':
            printf(" JJJJJ \n");
            printf("     J \n");
            printf("     J \n");
            printf(" JJJJ  \n");
            break;
        // Add more letters according to the fun
        case 'k':
            printf("K    K \n");
            printf("K  K  \n");
            printf("KK    \n");
            printf("K    K \n");
            break;
        case 'l':
            printf("L     \n");
            printf("L     \n");
            printf("L     \n");
            printf("LLLLL \n");
            break;
        case 'm':
            printf("M    M \n");
            printf("MM  MM \n");
            printf("M MM M \n");
            printf("M    M \n");
            break;
        case 'n':
            printf("N    N \n");
            printf("NN   N \n");
            printf("N N  N \n");
            printf("N    N \n");
            break;
        case 'o':
            printf(" OOOO  \n");
            printf("O    O \n");
            printf("O    O \n");
            printf(" OOOO  \n");
            break;
        case 'p':
            printf("PPPPPP \n");
            printf("P    P \n");
            printf("PPPPPP \n");
            printf("P      \n");
            break;
        // Completing the ASCII art set
        case 'q':
            printf(" QQQQ  \n");
            printf("Q    Q \n");
            printf(" QQQQ  \n");
            printf("    Q  \n");
            break;
        case 'r':
            printf("RRRRRR \n");
            printf("R    R \n");
            printf("RRRRRR \n");
            printf("R   R  \n");
            break;
        case 's':
            printf(" SSSSS \n");
            printf("S      \n");
            printf(" SSSSS \n");
            printf("      S \n");
            break;
        case 't':
            printf("TTTTTT \n");
            printf("  T    \n");
            printf("  T    \n");
            printf("  T    \n");
            break;
        case 'u':
            printf("U    U \n");
            printf("U    U \n");
            printf("U    U \n");
            printf(" UUUU  \n");
            break;
        case 'v':
            printf("V    V \n");
            printf("V    V \n");
            printf(" V  V  \n");
            printf("  VV   \n");
            break;
        case 'w':
            printf("W     W\n");
            printf("W     W\n");
            printf("W  W  W\n");
            printf(" W W W \n");
            break;
        case 'x':
            printf("X    X \n");
            printf(" X  X  \n");
            printf("  XX   \n");
            printf(" X  X  \n");
            break;
        case 'y':
            printf("Y    Y \n");
            printf(" Y  Y  \n");
            printf("  YY   \n");
            printf("  Y    \n");
            break;
        case 'z':
            printf("ZZZZZZ \n");
            printf("   Z   \n");
            printf("  Z    \n");
            printf("ZZZZZZ \n");
            break;
        case ' ':
            printf("       \n");
            printf("       \n");
            printf("       \n");
            printf("       \n");
            break;
        default:
            printf("Character '%c' not supported!\n", letter);
            break;
    }
}