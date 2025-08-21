//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

void print_ascii_art(char *art) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (art[i * WIDTH + j] == '1') {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    char art[HEIGHT * WIDTH];
    memset(art, '0', sizeof(art));

    int x = 0, y = 0;
    int dir = 0;  // 0: right, 1: down, 2: left, 3: up

    while (1) {
        system("clear");
        print_ascii_art(art);

        if (dir == 0) {
            x++;
            if (x >= WIDTH) {
                dir = 1;
            }
        } else if (dir == 1) {
            y++;
            if (y >= HEIGHT) {
                dir = 2;
            }
        } else if (dir == 2) {
            x--;
            if (x < 0) {
                dir = 3;
            }
        } else if (dir == 3) {
            y--;
            if (y < 0) {
                dir = 0;
            }
        }

        if (dir == 0) {
            art[y * WIDTH + x] = '1';
        }
    }

    return 0;
}