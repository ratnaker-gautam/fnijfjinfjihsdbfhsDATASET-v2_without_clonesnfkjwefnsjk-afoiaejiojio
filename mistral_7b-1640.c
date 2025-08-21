//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Ken Thompson
#include <stdio.h>
#define WIDTH 21
#define HEIGHT 11

void print_spiral(char c) {
    int x, y, i, j, len, dir = 0;

    x = y = 0;
    len = WIDTH * HEIGHT;

    while (len--) {
        putchar(c);
        switch (dir) {
            case 0:
                if (!++x) {
                    y--;
                    dir = 1;
                }
                break;
            case 1:
                if (!--y) {
                    x++;
                    dir = 2;
                }
                break;
            case 2:
                if (!--x) {
                    y++;
                    dir = 3;
                }
                break;
            case 3:
                if (!++y) {
                    x--;
                    dir = 0;
                }
                break;
        }

        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            c += (x + y) % 2 == 0 ? ' ' : '*';
        }
    }
}

int main() {
    char c = '*';

    printf("Printing a spiral pattern:\n");
    print_spiral(c);
    printf("\n");

    return 0;
}