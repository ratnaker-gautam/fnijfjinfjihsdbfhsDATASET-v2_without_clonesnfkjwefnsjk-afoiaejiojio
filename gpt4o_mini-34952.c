//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

// Function to generate ASCII art from a given character
void generateCharArt(char c) {
    switch(c) {
        case 'A':
            printf("   A   \n  A A  \n AAAAA \nA     A\n");
            break;
        case 'B':
            printf("BBBBB \nB    B\nBBBBB \nB    B\nBBBBB \n");
            break;
        case 'C':
            printf(" CCCCC \nC     \nC     \n CCCCC \n");
            break;
        case 'D':
            printf("DDDDD \nD    D\nD    D\nDDDDD \n");
            break;
        case 'E':
            printf("EEEEE \nE     \nEEEEE \nE     \nEEEEE \n");
            break;
        case 'F':
            printf("FFFFFF \nF     \nFFFFF \nF     \nF     \n");
            break;
        case 'G':
            printf(" GGGGG \nG     \nG  GGG\n GGGGG \n");
            break;
        case 'H':
            printf("H     H\nH     H\nHHHHHHH\nH     H\nH     H\n");
            break;
        case 'I':
            printf("IIIIII\n  I   \n  I   \nIIIIII\n");
            break;
        case 'J':
            printf("JJJJJJ\n    J \n    J \n JJJJJ\n");
            break;
        case 'K':
            printf("K    K\nK  K  \nKKK   \nK  K  \nK    K\n");
            break;
        case 'L':
            printf("L     \nL     \nL     \nLLLLL \n");
            break;
        case 'M':
            printf("M     M\nMM   MM\nM M M M\nM     M\n");
            break;
        case 'N':
            printf("N     N\nNN    N\nN N   N\nN  N  N\n");
            break;
        case 'O':
            printf(" OOOOO \nO     O\nO     O\n OOOOO \n");
            break;
        case 'P':
            printf("PPPPP \nP    P\nPPPPP \nP     \nP     \n");
            break;
        case 'Q':
            printf(" QQQQQ \nQ     Q\nQ     Q\n QQQQQ \n     Q\n");
            break;
        case 'R':
            printf("RRRRR \nR    R\nRRRRR \nR   R \nR    R\n");
            break;
        case 'S':
            printf(" SSSSS \nS     S\n SSSSS \n      S\n SSSSS \n");
            break;
        case 'T':
            printf("TTTTTT\n  T   \n  T   \n  T   \n");
            break;
        case 'U':
            printf("U     U\nU     U\nU     U\n UUUUU \n");
            break;
        case 'V':
            printf("V     V\nV     V\n V   V \n  V V  \n   V   \n");
            break;
        case 'W':
            printf("W     W\nW  W  W\nW W W W\n W W W \n");
            break;
        case 'X':
            printf("X     X\n X   X \n  X X  \n X   X \nX     X\n");
            break;
        case 'Y':
            printf("Y     Y\n Y   Y \n  Y Y  \n   Y   \n   Y   \n");
            break;
        case 'Z':
            printf("ZZZZZZ\n    Z \n   Z  \n  Z   \nZZZZZZ\n");
            break;
        default:
            printf("Character '%c' not defined in ASCII art.\n", c);
            break;
    }
}

// Function to convert input text to ASCII art
void textToAsciiArt(char* input) {
    for(int i = 0; i < strlen(input); i++) {
        if(input[i] >= 'A' && input[i] <= 'Z') {
            generateCharArt(input[i]);
        } else if(input[i] >= 'a' && input[i] <= 'z') {
            generateCharArt(input[i] - 'a' + 'A');  // Convert to uppercase
        } else if(input[i] == ' ') {
            printf("\n");  // Print a newline for spaces
        } else {
            printf("Character '%c' not supported in ASCII art.\n", input[i]);
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the C Text to ASCII Art Generator!\n");
    printf("Please enter your text (up to %d characters):\n", MAX_INPUT_LENGTH);
    
    // Get user input
    fgets(input, sizeof(input), stdin);
    
    // Remove trailing newline
    input[strcspn(input, "\n")] = 0; 
    
    printf("Generating ASCII Art for: %s\n", input);
    
    // Convert input text to ASCII art
    textToAsciiArt(input);
    
    return 0;
}