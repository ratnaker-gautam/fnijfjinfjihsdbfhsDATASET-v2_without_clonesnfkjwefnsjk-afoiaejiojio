//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define ASCII_ART_WIDTH 80
#define ASCII_ART_HEIGHT 24

typedef struct {
    char *text;
    int font;
    int color;
} TextBlock;

void draw_ascii_art(TextBlock *blocks, int num_blocks, int x, int y) {
    for (int i = 0; i < num_blocks; i++) {
        int len = strlen(blocks[i].text);
        for (int j = 0; j < len; j++) {
            char c = tolower(blocks[i].text[j]);
            if (c >= 'a' && c <= 'z') {
                int index = c - 'a';
                int ascii_code = 32 + (index * 6);
                printf("%c", ascii_code);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    TextBlock blocks[] = {
        {"Cyberpunk ASCII Art Generator", 1, 7},
        {"Enter your desired text:", 1, 7},
        {"Font 1:", 1, 1},
        {"Font 2:", 1, 1},
        {"Font 3:", 1, 1},
        {"Color 1:", 1, 1},
        {"Color 2:", 1, 1},
        {"Color 3:", 1, 1}
    };

    int num_blocks = sizeof(blocks) / sizeof(TextBlock);
    int x = (ASCII_ART_WIDTH - 40) / 2;
    int y = (ASCII_ART_HEIGHT - 8) / 2;

    draw_ascii_art(blocks, num_blocks, x, y);

    return 0;
}