//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

// Define a simple ASCII art for each letter
char* getAsciiArt(char c) {
    switch (c) {
        case 'A': return "   A   \n  A A  \n AAAAA \nA     A\n";
        case 'B': return "BBBBB  \nB    B \nBBBBB  \nB    B \nBBBBB  \n";
        case 'C': return " CCCCC \nC      \nC      \n CCCCC \n";
        case 'D': return "DDDDD  \nD    D \nD    D \nDDDDD  \n";
        case 'E': return "EEEEEE \nE      \nEEEEE  \nE      \nEEEEEE \n";
        case 'F': return "FFFFFF \nF      \nFFFFF  \nF      \nF      \n";
        case 'G': return " GGGGG \nG      \nG  GGG \n GGGGG \n";
        case 'H': return "H     H\nH     H\nHHHHHHH\nH     H\nH     H\n";
        case 'I': return "IIIII  \n  I    \n  I    \nIIIII  \n";
        case 'J': return "JJJJJJ\n   J  \n   J  \nJJJJJJ\n";
        case 'K': return "K    K \nK  K  \nK K   \nK  K  \nK    K\n";
        case 'L': return "L      \nL      \nL      \nLLLLLL \n";
        case 'M': return "M     M\nMM   MM\nM M M M\nM     M\n";
        case 'N': return "N     N\nN N   N\nN  N N\nN    N\n";
        case 'O': return " OOOOO \nO     O\nO     O\n OOOOO \n";
        case 'P': return "PPPPP  \nP    P \nPPPPP  \nP      \n";
        case 'Q': return " QQQQQ \nQ     Q\nQ  Q  Q\n QQQQQ \n";
        case 'R': return "RRRRR  \nR    R \nRRRRR  \nR R    \n";
        case 'S': return " SSSSS \nS      \n SSSS  \n     S \n SSSSS \n";
        case 'T': return "TTTTTTT\n   T   \n   T   \n   T   \n";
        case 'U': return "U     U\nU     U\nU     U\n UUUUU \n";
        case 'V': return "V     V\n V   V \n  V V  \n   V   \n";
        case 'W': return "W     W\nW  W  W\nW W W W\n W   W \n";
        case 'X': return "X     X\n X   X \n  X X  \n X   X \n";
        case 'Y': return "Y     Y\n Y   Y \n  Y Y  \n   Y   \n";
        case 'Z': return "ZZZZZZ \n     Z \n    Z  \nZZZZZZ \n";
        case ' ': return "       \n       \n       \n       \n"; // Space
        default: return "       \n       \n       \n       \n"; // Unknown characters
    }
}

void printAsciiArt(char* text) {
    int i;
    for (i = 0; i < strlen(text); i++) {
        char c = text[i];

        // Convert lowercase to uppercase
        if (c >= 'a' && c <= 'z') {
            c = c - ('a' - 'A');
        }

        // Get ASCII art for the character
        char* art = getAsciiArt(c);

        // Print the ASCII art
        printf("%s", art);
    }
}

int main() {
    char text[100];

    // Introduction and user prompt
    printf("Welcome to the C Text to ASCII Art Generator!\n");
    printf("Please enter text (up to 99 characters): ");
    
    fgets(text, sizeof(text), stdin); // Read user input
    text[strcspn(text, "\n")] = 0; // Remove the newline character

    printf("\nHere is your ASCII art:\n\n");
    printAsciiArt(text); // Print the ASCII art

    return 0;
}