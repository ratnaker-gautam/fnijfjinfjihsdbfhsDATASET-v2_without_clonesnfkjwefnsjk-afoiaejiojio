//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 5
#define WIDTH 10

typedef struct invader {
    int x;
    int y;
} invader;

invader invaders[HEIGHT][WIDTH];

void draw_invaders() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (invaders[y][x].x != -1) {
                printf("%c", invaders[y][x].x + 65);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_invaders() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (invaders[y][x].x != -1) {
                invaders[y][x].x++;
                if (invaders[y][x].x == WIDTH - 1) {
                    invaders[y][x].x = -1;
                    invaders[y][x].y++;
                }
            }
        }
    }
}

int main() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            invaders[y][x].x = -1;
        }
    }

    invaders[0][0].x = 0;
    invaders[0][1].x = 1;
    invaders[0][2].x = 2;

    draw_invaders();

    move_invaders();

    draw_invaders();

    return 0;
}