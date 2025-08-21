//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLS 5
#define MAX_ROWS 10

typedef struct Ship {
    int x, y;
    int direction;
} Ship;

Ship ships[MAX_COLS * MAX_ROWS];

void initializeShips() {
    for (int i = 0; i < MAX_COLS * MAX_ROWS; i++) {
        ships[i].x = -1;
        ships[i].y = -1;
        ships[i].direction = -1;
    }
}

void moveShips() {
    for (int i = 0; i < MAX_COLS * MAX_ROWS; i++) {
        switch (ships[i].direction) {
            case 0:
                ships[i].x++;
                break;
            case 1:
                ships[i].x--;
                break;
            case 2:
                ships[i].y++;
                break;
            case 3:
                ships[i].y--;
                break;
        }
    }
}

void drawShips() {
    for (int i = 0; i < MAX_COLS * MAX_ROWS; i++) {
        if (ships[i].x != -1 && ships[i].y != -1) {
            printf("O ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
}

int main() {
    initializeShips();

    // Game loop
    while (1) {
        moveShips();
        drawShips();
    }

    return 0;
}