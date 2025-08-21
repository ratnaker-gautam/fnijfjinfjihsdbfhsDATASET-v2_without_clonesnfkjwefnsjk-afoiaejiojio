//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 10

#define BULLET_SPEED 5
#define SHIP_SPEED 3

typedef struct Ship {
    int x, y;
    int direction;
    int health;
} Ship;

Ship ships[2];

void initializeShips() {
    ships[0].x = 0;
    ships[0].y = ROWS - 1;
    ships[0].direction = 1;
    ships[0].health = 3;

    ships[1].x = COLS - 1;
    ships[1].y = ROWS - 1;
    ships[1].direction = -1;
    ships[1].health = 3;
}

void drawBoard() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (ships[0].x == c && ships[0].y == r) {
                printf("S ");
            } else if (ships[1].x == c && ships[1].y == r) {
                printf("O ");
            } else if (r == 0) {
                printf("--- ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveShips() {
    switch (ships[0].direction) {
        case 1:
            ships[0].x++;
            break;
        case -1:
            ships[0].x--;
            break;
    }

    switch (ships[1].direction) {
        case 1:
            ships[1].x++;
            break;
        case -1:
            ships[1].x--;
            break;
    }
}

void updateHealth() {
    if (ships[0].health <= 0) {
        printf("Game Over! Ship 1 has been destroyed!");
        exit(0);
    }

    if (ships[1].health <= 0) {
        printf("Game Over! Ship 2 has been destroyed!");
        exit(0);
    }
}

int main() {
    initializeShips();

    while (1) {
        drawBoard();
        moveShips();
        updateHealth();

        sleep(1);
    }

    return 0;
}