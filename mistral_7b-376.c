//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10

typedef struct {
    char text[WIDTH];
    int ascii[WIDTH][HEIGHT];
} text_ascii;

void generate_ascii(text_ascii *ta, int x, int y, char c) {
    int i, j;

    if (c == '\0')
        return;

    for (i = y; i < y + 3; i++) {
        for (j = x; j < x + 3; j++) {
            if (i == y) {
                if (j == x)
                    ta->ascii[x][y] = c - ' ' + 48;
                else if (j > x)
                    ta->ascii[x][y] = 220;
                else
                    ta->ascii[x][y] = 196;
            } else if (i > y) {
                if (j == x)
                    ta->ascii[x][y] = 179;
                else {
                    ta->ascii[x][y] = 195;
                    if (j > x)
                        ta->ascii[x][y] += 92;
                }
            }
        }
    }

    generate_ascii(ta, x + 1, y, ta->text[x + 1]);
    generate_ascii(ta, x, y + 1, ta->text[y + 1]);
}

void print_ascii(text_ascii ta) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0)
                printf("%c", 35 + ta.ascii[j][i]);
            else
                printf("%c", ta.ascii[j][i]);
        }
        printf("\n");
    }
}

int main() {
    text_ascii ta = {"The quick brown fox jumps over the lazy dog.", 0};

    strncpy(ta.text, ta.text, WIDTH);

    generate_ascii(&ta, 0, 0, ta.text[0]);

    print_ascii(ta);

    return 0;
}