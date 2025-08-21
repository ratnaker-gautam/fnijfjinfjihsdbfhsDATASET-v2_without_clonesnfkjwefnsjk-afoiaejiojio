//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void print_ascii_art(char *text);
void print_character_art(char ch);

int main() {
    char input[100];

    printf("Welcome to the Awesome Text to ASCII Art Generator!\n");
    printf("Enter a message to convert into ASCII art (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    printf("\nYour ASCII Art Representation:\n\n");
    print_ascii_art(input);

    return 0;
}

void print_ascii_art(char *text) {
    for (int i = 0; i < strlen(text); i++) {
        char ch = text[i];
        print_character_art(ch);
    }
    printf("\n");
}

void print_character_art(char ch) {
    switch (toupper(ch)) {
        case 'A': 
            printf("   A   \n");
            printf("  A A  \n");
            printf(" AAAAA \n");
            printf("A     A\n");
            printf("A     A\n");
            break;
        case 'B':
            printf("BBBBB \n");
            printf("B    B\n");
            printf("BBBBB \n");
            printf("B    B\n");
            printf("BBBBB \n");
            break;
        case 'C':
            printf(" CCC  \n");
            printf("C   C \n");
            printf("C     \n");
            printf("C   C \n");
            printf(" CCC  \n");
            break;
        case 'D':
            printf("DDDDD \n");
            printf("D    D\n");
            printf("D    D\n");
            printf("D    D\n");
            printf("DDDDD \n");
            break;
        case 'E':
            printf("EEEEE \n");
            printf("E     \n");
            printf("EEEEE \n");
            printf("E     \n");
            printf("EEEEE \n");
            break;
        case 'F':
            printf("FFFFF \n");
            printf("F     \n");
            printf("FFFFF \n");
            printf("F     \n");
            printf("F     \n");
            break;
        case 'G':
            printf(" GGG  \n");
            printf("G   G \n");
            printf("G     \n");
            printf("G  G  \n");
            printf(" GGG  \n");
            break;
        case 'H':
            printf("H    H\n");
            printf("H    H\n");
            printf("HHHHHH\n");
            printf("H    H\n");
            printf("H    H\n");
            break;
        case 'I':
            printf(" II   \n");
            printf("  II  \n");
            printf(" II   \n");
            printf(" II   \n");
            printf(" IIII \n");
            break;
        case 'J':
            printf("   JJJ\n");
            printf("   JJJ\n");
            printf("   JJJ\n");
            printf(" JJJ J\n");
            printf("  JJJ \n");
            break;
        case 'K':
            printf("K    K\n");
            printf("K   K \n");
            printf("KKKK  \n");
            printf("K   K \n");
            printf("K    K\n");
            break;
        case 'L':
            printf("L     \n");
            printf("L     \n");
            printf("L     \n");
            printf("L     \n");
            printf("LLLLL \n");
            break;
        case 'M':
            printf("M     M\n");
            printf("MM   MM\n");
            printf("M M M M\n");
            printf("M     M\n");
            printf("M     M\n");
            break;
        case 'N':
            printf("N    N\n");
            printf("N N  N\n");
            printf("N  N N\n");
            printf("N   NN\n");
            printf("N    N\n");
            break;
        case 'O':
            printf(" OOO  \n");
            printf("O   O \n");
            printf("O   O \n");
            printf("O   O \n");
            printf(" OOO  \n");
            break;
        case 'P':
            printf("PPPPP \n");
            printf("P    P\n");
            printf("PPPPP \n");
            printf("P     \n");
            printf("P     \n");
            break;
        case 'Q':
            printf(" QQQ  \n");
            printf("Q   Q \n");
            printf("Q   Q \n");
            printf(" QQQ Q\n");
            printf("    Q \n");
            break;
        case 'R':
            printf("RRRRR \n");
            printf("R    R\n");
            printf("RRRRR \n");
            printf("R  R  \n");
            printf("R    R\n");
            break;
        case 'S':
            printf(" SSS  \n");
            printf("S    S \n");
            printf(" SSS  \n");
            printf("     S \n");
            printf(" SSS  \n");
            break;
        case 'T':
            printf("TTTTTT\n");
            printf("  TT  \n");
            printf("  TT  \n");
            printf("  TT  \n");
            printf("  TT  \n");
            break;
        case 'U':
            printf("U    U\n");
            printf("U    U\n");
            printf("U    U\n");
            printf(" UUUU \n");
            printf("      \n");
            break;
        case 'V':
            printf("V     V\n");
            printf(" V   V\n");
            printf("  V V \n");
            printf("   V  \n");
            printf("      \n");
            break;
        case 'W':
            printf("W     W\n");
            printf("W  W  W\n");
            printf("W W W W\n");
            printf("WW   WW\n");
            printf("       \n");
            break;
        case 'X':
            printf("X     X\n");
            printf(" X   X\n");
            printf("  X X \n");
            printf("   X  \n");
            printf("      \n");
            break;
        case 'Y':
            printf("Y     Y\n");
            printf(" Y   Y\n");
            printf("  Y Y \n");
            printf("   Y  \n");
            printf("      \n");
            break;
        case 'Z':
            printf("ZZZZZZ\n");
            printf("   ZZ \n");
            printf("  ZZ  \n");
            printf(" ZZ   \n");
            printf("ZZZZZZ\n");
            break;
        case ' ':
            printf("       \n");
            printf("       \n");
            printf("       \n");
            printf("       \n");
            printf("       \n");
            break;
        default:
            printf(" Character '%c' is not supported \n", ch);
            break;
    }
    printf("\n"); // Add a new line for better formatting
}