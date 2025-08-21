//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define ASCII_WIDTH  8
#define ASCII_HEIGHT 5

const char *ascii_map[128][ASCII_HEIGHT] = {
    [32] = {"       ", "       ", "       ", "       ", "       "},
    [65] = {"   A   ", "  A A  ", " AAAAA ", "A     A", "A     A"},
    [66] = {" BBBB  ", "B    B ", "BBBBB  ", "B    B ", " BBBB  "},
    [67] = {" CCCC  ", "C      ", "C      ", "C      ", " CCCC  "},
    [68] = {"DDDD   ", "D   D  ", "D   D  ", "D   D  ", "DDDD   "},
    [69] = {"EEEEE  ", "E      ", "EEEEE  ", "E      ", "EEEEE  "},
    [70] = {"EEEEE  ", "E      ", "EEEEE  ", "E      ", "E      "},
    [71] = {" GGGG  ", "G      ", "G  GGG ", "G    G ", " GGGG  "},
    [72] = {"H     H", "H     H", "HHHHHHH", "H     H", "H     H"},
    [73] = {" IIIII ", "   I   ", "   I   ", "   I   ", " IIIII "},
    [74] = {"   JJJ ", "     J ", "     J ", "J    J ", " JJJJ  "},
    [75] = {"K    K ", "K  K   ", "KK     ", "K  K   ", "K    K "},
    [76] = {"L      ", "L      ", "L      ", "L      ", "LLLLLLL"},
    [77] = {"M     M", "MM   MM", "M M M M", "M     M", "M     M"},
    [78] = {"N     N", "N N   N", "N  N  N", "N   N N", "N     N"},
    [79] = {" OOOO  ", "O    O ", "O    O ", "O    O ", " OOOO  "},
    [80] = {"PPPP   ", "P   P  ", "PPPP   ", "P      ", "P      "},
    [81] = {" QQQQ  ", "Q    Q ", "Q    Q ", " QQQQ  ", "    Q  "},
    [82] = {"RRRRR  ", "R    R ", "RRRRR  ", "R   R  ", "R    R "},
    [83] = {" SSSS  ", "S      ", " SSSS  ", "     S ", " SSSS  "},
    [84] = {"TTTTTTT", "   T   ", "   T   ", "   T   ", "   T   "},
    [85] = {"U     U", "U     U", "U     U", "U     U", " UUUUU "},
    [86] = {"V     V", "V     V", " V   V ", "  V V  ", "   V   "},
    [87] = {"W     W", "W     W", "W  W  W", "WW   WW", "W     W"},
    [88] = {"X     X", " X   X ", "  X X  ", " X   X ", "X     X"},
    [89] = {"Y     Y", " Y   Y ", "  Y Y  ", "   Y   ", "   Y   "},
    [90] = {"ZZZZZZZ", "     Z ", "    Z  ", "   Z   ", "ZZZZZZZ"},
    // ... Add more ASCII characters as needed (for simplicity, I'm skipping several) ...
};

void print_ascii_art(const char *input) {
    int len = strlen(input);
    
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; i < len; i++) {
            char ch = input[i];
            if (ch >= 0 && ch < 128) {
                printf("%s", ascii_map[ch][row]);
            } else {
                printf("       "); // For unsupported characters
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character

    printf("\nASCII Art of your input:\n");
    print_ascii_art(input);
    
    return 0;
}