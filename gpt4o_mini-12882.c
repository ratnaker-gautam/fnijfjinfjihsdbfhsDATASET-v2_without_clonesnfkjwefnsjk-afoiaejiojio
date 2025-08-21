//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_ascii_art(char *text) {
    int i, j;
    int length = strlen(text);
    
    // ASCII art character mapping
    char *ascii_art[128] = { " ", " ", " ", " ", " ", " ", " ", " ", " ", " ", 
                              " ", " ", " ", " ", " ", " ", " ", " ", " ", " ",
                              // 32 to 64 -> space to '@'
                              "  *  ", " * * ", "*****", " * * ", "*****",
                              " * * ", " * * ", "     ", " * * ", " * * ",
                              // 65 to 90 -> A to Z
                              "  A  ", " A A ", "AAAAA", "A   A", "A   A",
                              "A   A", "AAAAA", "     ", "B   B", "BBBB ",
                              "B   B", "B   B", "BBBB ", "CCCCC", "C    ",
                              "C    ", "CCCCC", "     ", "D   D", "D   D",
                              "D   D", "D   D", "DDDD ", "EEEEE", "E    ",
                              "E    ", "EEEEE", "     ", "F   F", "FFFFF",
                              "F    ", "F    ", "     ", "G    ", "G    ",
                              // 91 to 96 -> [ to `
                              "G  G ", "GGGGG", "     ", "H   H", "H   H",
                              "HHHHH", "H   H", "H   H", "     ", "I   I",
                              // 97 to 122 -> a to z
                              "IIII ", "  J  ", "   J ", "   J ", "JJJJ ",
                              "     ", "K   K", "K  K ", "KKK  ", "K  K ",
                              "K   K", "     ", "L    ", "L    ", "L    ",
                              "L    ", "LLLLL", "     ", "M   M", "MM MM",
                              "M M M", "M   M", "M   M", "     ", "N   N",
                              "NN N ", "N N N", "N   N", "     ", "O   O",
                              "O   O", "O   O", "O   O", " OOOO", 
                              "     ", "P    ", "P    ", "P    ", "PPPP ",
                              "P    ", "P    ", "     ", "Q    ", "Q    ",
                              "Q    ", "Q    ", "QQQQ ", "     ",
                              "R    ", "R    ", "R    ", "RRR  ", "R R  ",
                              "     ", "     ", "S    ", "S    ", "S    ",
                              "SSSSS", "     ", "     ", "T TTT", "  T  ",
                              "  T  ", "  T  ", "TTTT ", "     ", "U   U",
                              // 123 to 126 -> { to ~
                              "U   U", "U   U", "U   U", " UUU ", "     ",
                              "V   V", "V   V", " V V ", " V V ", " V V ",
                              " VVV ", "     ", "W   W", "W   W", "W   W",
                              "W   W", " W W ", " W W ", " W W ", "  W  ",
                              // new lines and errors for input
                              "  *  ", "*   *", "*  * ", "*****",  // asterisk art for unrecognized characters
                              "*   *", "     ", "     ", "     " };

    for (i = 0; i < 5; ++i) { // 5 lines for each character
        for (j = 0; j < length; ++j) {
            unsigned char c = text[j];

            if (c < 0 || c > 127) {
                c = 127; // Handle out of range characters
            }

            printf("%s ", ascii_art[c]);
        }
        printf("\n");
    }
}

int main() {
    char input[1024];

    printf("Enter text to convert to ASCII Art (max 1024 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline character

    printf("\nASCII Art for \"%s\":\n\n", input);
    print_ascii_art(input);

    return 0;
}