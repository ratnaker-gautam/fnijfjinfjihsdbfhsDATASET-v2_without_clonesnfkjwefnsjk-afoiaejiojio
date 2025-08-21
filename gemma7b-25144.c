//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROW 20
#define MAX_COL 40

typedef struct invader {
    int x, y;
    char direction;
} invader;

invader invaders[MAX_ROW][MAX_COL];

void initializeInvaders() {
    for (int r = 0; r < MAX_ROW; r++) {
        for (int c = 0; c < MAX_COL; c++) {
            invaders[r][c].x = -1;
            invaders[r][c].y = -1;
            invaders[r][c].direction = ' ';
        }
    }
}

void drawInvaders() {
    for (int r = 0; r < MAX_ROW; r++) {
        for (int c = 0; c < MAX_COL; c++) {
            if (invaders[r][c].x != -1) {
                printf("%c ", invaders[r][c].direction);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void moveInvaders() {
    time_t t = time(NULL);
    int delay = t % 2;

    for (int r = 0; r < MAX_ROW; r++) {
        for (int c = 0; c < MAX_COL; c++) {
            if (invaders[r][c].x != -1) {
                switch (invaders[r][c].direction) {
                    case 'r':
                        invaders[r][c].x++;
                        break;
                    case 'l':
                        invaders[r][c].x--;
                        break;
                    case 'u':
                        invaders[r][c].y--;
                        break;
                    case 'd':
                        invaders[r][c].y++;
                        break;
                }

                if (invaders[r][c].x == MAX_COL - 1) {
                    invaders[r][c].direction = 'u';
                } else if (invaders[r][c].x == 0) {
                    invaders[r][c].direction = 'r';
                }

                if (invaders[r][c].y == MAX_ROW - 1) {
                    invaders[r][c].direction = 'l';
                } else if (invaders[r][c].y == 0) {
                    invaders[r][c].direction = 'd';
                }
            }
        }
    }
}

int main() {
    initializeInvaders();

    while (1) {
        drawInvaders();
        moveInvaders();

        if (invaders[0][0].x == MAX_COL - 1) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}