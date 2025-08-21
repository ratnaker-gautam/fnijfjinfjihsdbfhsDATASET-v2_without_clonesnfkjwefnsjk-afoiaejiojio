//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

typedef struct invader {
    int x, y;
    char direction;
} invader_t;

invader_t invaders[ROWS][COLS] = {{
    {0, 0, 'R'},
    {1, 0, 'R'},
    {2, 0, 'R'},
    {3, 0, 'R'},
    {4, 0, 'R'}
}};

void draw_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (invaders[r][c].x != -1) {
                printf("%c ", invaders[r][c].x + 1);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            switch (invaders[r][c].direction) {
                case 'R':
                    invaders[r][c].x++;
                    break;
                case 'L':
                    invaders[r][c].x--;
                    break;
                case 'U':
                    invaders[r][c].y--;
                    break;
                case 'D':
                    invaders[r][c].y++;
                    break;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    draw_invaders();
    move_invaders();
    draw_invaders();

    return 0;
}