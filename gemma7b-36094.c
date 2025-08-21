//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

typedef struct invader {
    int x, y;
    int dir;
    char symbol;
} invader;

invader invaders[ROWS][COLS];

void initialize_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            invaders[r][c].x = c;
            invaders[r][c].y = r;
            invaders[r][c].dir = 1;
            invaders[r][c].symbol = 'O';
        }
    }
}

void move_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            switch (invaders[r][c].dir) {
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

            if (invaders[r][c].x >= COLS - 1) {
                invaders[r][c].dir = 2;
            } else if (invaders[r][c].x <= 0) {
                invaders[r][c].dir = 1;
            }

            if (invaders[r][c].y >= ROWS - 1) {
                // Game Over
                printf("Game Over!\n");
                exit(0);
            }
        }
    }
}

void draw_invaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%c ", invaders[r][c].symbol);
        }
        printf("\n");
    }
}

int main() {
    initialize_invaders();

    while (1) {
        move_invaders();
        draw_invaders();

        sleep(1);
    }

    return 0;
}