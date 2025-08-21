//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 40

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

typedef struct Ship {
    int x;
    int y;
    int direction;
    int lives;
} Ship;

Ship ships[MAX_ROWS][MAX_COLS] = {{0}};

void initializeShips() {
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            ships[r][c].x = -1;
            ships[r][c].y = -1;
            ships[r][c].direction = 0;
            ships[r][c].lives = 3;
        }
    }
}

void moveShips() {
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            if (ships[r][c].x != -1) {
                switch (ships[r][c].direction) {
                    case 0:
                        ships[r][c].x++;
                        break;
                    case 1:
                        ships[r][c].x--;
                        break;
                    case 2:
                        ships[r][c].y++;
                        break;
                    case 3:
                        ships[r][c].y--;
                        break;
                }

                if (ships[r][c].x >= MAX_COLS - SHIP_WIDTH || ships[r][c].x <= -1) {
                    ships[r][c].direction = (ships[r][c].direction + 1) % 4;
                }

                if (ships[r][c].y >= MAX_ROWS - SHIP_HEIGHT || ships[r][c].y <= -1) {
                    ships[r][c].direction = (ships[r][c].direction + 1) % 4;
                }
            }
        }
    }
}

void drawShips() {
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            if (ships[r][c].x != -1) {
                printf("O ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    initializeShips();

    int score = 0;

    while (1) {
        moveShips();
        drawShips();

        if (ships[0][0].lives == 0) {
            printf("Game Over! Your score is: %d\n", score);
            break;
        }

        score++;
    }

    return 0;
}