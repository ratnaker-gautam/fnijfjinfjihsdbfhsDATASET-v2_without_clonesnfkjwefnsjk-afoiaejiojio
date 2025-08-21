//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 32
#define HEIGHT 16

typedef struct {
    char symbol;
    unsigned char ascii[HEIGHT][WIDTH];
} Character;

Character characters[256];

void init_ascii(Character *c, char symbol) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i < 3 || i > HEIGHT - 3 || j < 3 || j > WIDTH - 3)
                c->ascii[i][j] = '*';
            else {
                int intensity = (j + i < WIDTH + HEIGHT) ? 1 : -1;
                c->ascii[i][j] = symbol + intensity;
            }
        }
    }
}

void print_ascii(const Character *c) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j)
            putchar(c->ascii[i][j]);
        putchar('\n');
    }
}

int main() {
    memset(characters, 0, sizeof(characters));

    const char *text = "Hello World!";

    for (int i = 0; text[i]; ++i) {
        Character *c = &characters[text[i]];
        init_ascii(c, text[i]);
    }

    for (int i = 0; text[i]; ++i) {
        const Character *c = &characters[text[i]];
        print_ascii(c);
    }

    return 0;
}