//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_ascii_art(char c) {
    char *ascii_art[] = {
        "   ##    ##    ##    ##   #####   ",  // A
        "  #  #   ##    ##    ##   #   #   ",  // B
        " #####   ##    ##    ##   #####   ",  // C
        " ######  ##    ##    ##   #   #   ",  // D
        " #       ##    ##    ##   #####   ",  // E
        " ######  ###   ##    ##   #        ",  // F
        " #####   ##    ##    ##   #####    ",  // G
        " #   #   ###### ##    ##   #   #   ",  // H
        " ######  ##    ##    ##   #   #    ",  // I
        "     ##  ##    ##    ##   #####    ",  // J
        " #   #   ##    ##    ##   #   #    ",  // K
        " #       ##    ##    ##   #####    ",  // L
        " #   #   ##    ##    ##   #   #    ",  // M
        " #   #   ##    ##    ##   #   #    ",  // N
        " #####   ##    ##    ##   #####    ",  // O
        " ######  ##    ##    ##   #####    ",  // P
        " #####   ##    ##    ##   #   #    ",  // Q
        " ######  ##    ##    ##   #   #    ",  // R
        " #####   ##    ##    ##   #####    ",  // S
        " ######  ##    ##    ##   #   #    ",  // T
        " #  #    ##    ##    ##   #####    ",  // U
        " #  #    ##    ##    ##   #   #    ",  // V
        " #  #    ##    ##    ##   #   #    ",  // W
        " #  #    ##    ##    ##   #   #    ",  // X
        " #  #    ##    ##    ##   #   #    ",  // Y
        " ######  ####  #######   ##          ",  // Z
        "  ##      #        #   #####        ",  // 0
        "     #    #        #   #   #        ",  // 1
        "  ###     # # # # #   #####          ",  // 2
        "#######   #         #        #       ",  // 3
        "    #     # # # # #   #  #          ",  // 4
        "#######   #    #    #  ####          ",  // 5
        "       #  #   #    #  ######        ",  // 6
        "###########         #     #          ",  // 7
        "   ###     #  # #  #   ###           ",  // 8
        "   ## ##   ## ## ## #     ##         "   // 9
    };

    if(c >= 'A' && c <= 'Z') {
        printf("%s", ascii_art[c - 'A']);
    } else if (c >= '0' && c <= '9') {
        printf("%s", ascii_art[c - '0' + 26]);
    }
}

void convert_text_to_ascii_art(const char *text) {
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        if (c == ' ') {
            printf("\n");
            continue;
        }
        print_ascii_art(c);
        printf("\n");
    }
}

int main() {
    char input[256];

    printf("Enter the text to convert to ASCII Art (A-Z, 0-9):\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from input
    input[strcspn(input, "\n")] = 0;

    convert_text_to_ascii_art(input);
    
    return 0;
}