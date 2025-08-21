//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_ascii_art(char *text);
int get_char_index(char ch);
void print_space(int count, char fill);

const char *ascii_art_map[95] = {
    "   /\\   ",  // space
    "   /\\   ",      // !
    "          /\\     /\\   ", // "
    "  /\\  /  \\/\\   ", // #
    "   /\\  /\\  /\\   ", // $
    "        /\\  /  ", // %
    "   /\\   /  \\   ", // &
    "  /\\   ",  // '
    "   /\\ /\\/\\   ", // (
    "   /\\   ", // )
    "          /\\  \\   ", // *
    "          /\\   ", // +
    "   /\\       ", // ,
    "          /\\   ", // -
    "          /\\   ", // .
    "         /\\    ", // /
    "   /\\    /\\   /\\   ", // 0
    "   /\\     /\\   /\\    ", // 1
    "   /\\     /\\   /\\    ", // 2
    "   /\\    /\\   /\\    ", // 3
    "   /\\   /   \\ /\\   ", // 4
    " /\\    \\     /\\   ", // 5
    "  /\\    /\\   /\\    ", // 6
    " /    \\ /     \\    ", // 7
    "  /\\    /\\   /\\   ", // 8
    "   /\\  /    \\   ", // 9
    "   /\\   ", // :
    "  /\\     /\\   ", // ;
    "   /\\    /\\    ", // <
    "   /\\    /\\   ", // =
    " /\\     /\\   ", // >
    "   /\\     /\\    ", // ?
    "     /\\  \\   ", // @
    "   /\\   /\\   ", // A
    "   /\\   /\\   ", // B
    "  /\\   /\\   ", // C
    "   /\\   /\\   ", // D
    "    /\\   /\\   ", // E
    "   /\\    /\\   ", // F
    "  /\\   /   \\   ", // G
    "   /\\    /\\   ", // H
    "   /\\   /\\   ", // I
    "   /\\    /\\   ", // J
    "   /\\   /\\   ", // K
    "   /\\   /\\   ", // L
    "      /\\ /\\    ", // M
    "   /\\  / \\   ", // N
    "  /\\   /\\   /\\   ", // O
    "   /\\    /\\   ", // P
    "   /\\  /  \\  ", // Q
    "   /\\   /\\   ", // R
    "  /\\    /\\   ", // S
    "   /\\   /\\/   ", // T
    "   /\\   /\\   ", // U
    "   /  \\  /     ", // V
    "  /\\    /\\/\\   ", // W
    "  /\\  /\\/    ", // X
    "   /\\    /\\     ", // Y
    "   /\\   /    \\   ", // Z
};

void print_ascii_art(char *text) {
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] < 32 || text[i] > 126) {
            text[i] = ' '; // Replacing non-ASCII characters with space
        }
        int idx = get_char_index(text[i]);
        printf("%s\n", ascii_art_map[idx]);
    }
}

int get_char_index(char ch) {
    if (ch >= 32 && ch <= 126) {
        return ch - 32;
    }
    return 0; // default to space
}

void print_space(int count, char fill) {
    for (int i = 0; i < count; i++) {
        putchar(fill);
    }
}

int main() {
    char input[256];
    printf("Enter a string to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character from input
    print_ascii_art(input);
    return 0;
}