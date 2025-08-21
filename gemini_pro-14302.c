//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define ASCII_WIDTH 80
#define ASCII_HEIGHT 24

char ascii_map[ASCII_WIDTH][ASCII_HEIGHT];

void clear_ascii_map() {
    for (int i = 0; i < ASCII_WIDTH; i++) {
        for (int j = 0; j < ASCII_HEIGHT; j++) {
            ascii_map[i][j] = ' ';
        }
    }
}

void draw_text_to_ascii_map(const char *text) {
    int text_len = strlen(text);
    int x = 0, y = 0;
    for (int i = 0; i < text_len; i++) {
        char c = text[i];
        int ascii_code = (int) c;
        if (c == '\n') {
            y++;
            x = 0;
        } else {
            for (int j = 0; j < 8; j++) {
                int bitmask = (1 << j);
                int bit_set = (ascii_code & bitmask) != 0;
                ascii_map[x + j][y] = bit_set ? '#' : ' ';
            }
            x += 8;
        }
    }
}

void print_ascii_map() {
    for (int j = 0; j < ASCII_HEIGHT; j++) {
        for (int i = 0; i < ASCII_WIDTH; i++) {
            printf("%c", ascii_map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    clear_ascii_map();
    draw_text_to_ascii_map("ASCII ART GENERATOR");
    print_ascii_map();
    return 0;
}