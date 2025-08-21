//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 11

typedef struct invader {
    int x, y;
    int direction;
} invader;

invader invaders[ROWS][COLS] = {{
    {0, 0, 1},
    {1, 0, 1},
    {2, 0, 1},
    {3, 0, 1},
    {4, 0, 1}
}};

void draw_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (invaders[r][c].x != -1) {
                printf("O ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void move_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            switch (invaders[r][c].direction) {
                case 1:
                    invaders[r][c].x++;
                    break;
                case 2:
                    invaders[r][c].x--;
                    break;
                case 3:
                    invaders[r][c].y++;
                    break;
                case 4:
                    invaders[r][c].y--;
                    break;
            }
        }
    }
}

int main() {
    draw_invaders();
    move_invaders();
    draw_invaders();

    return 0;
}