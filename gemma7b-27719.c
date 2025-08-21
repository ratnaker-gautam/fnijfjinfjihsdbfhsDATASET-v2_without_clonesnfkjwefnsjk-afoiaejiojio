//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

#define SHIP_SIZE 3

typedef struct Ship {
    int x, y;
    int direction;
    int lives;
} Ship;

Ship ships[ROWS][COLS] = {{
    {0, 0, 1, 3},
    {1, 0, 1, 3},
    {2, 0, 1, 3},
    {3, 0, 1, 3},
    {4, 0, 1, 3}
}};

void draw_board() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%c ", ships[r][c].lives ? '*' : '.');
        }
        printf("\n");
    }
}

void move_ships() {
    time_t t = time(NULL);
    int dt = t % 2;

    switch (ships[0][0].direction) {
        case 0:
            ships[0][0].x++;
            break;
        case 1:
            ships[0][0].x--;
            break;
        case 2:
            ships[0][0].y++;
            break;
        case 3:
            ships[0][0].y--;
            break;
    }

    switch (ships[0][0].lives) {
        case 1:
            ships[0][0].direction = (dt == 0) ? 0 : 1;
            break;
        case 2:
            ships[0][0].direction = (dt == 0) ? 2 : 1;
            break;
        case 3:
            ships[0][0].direction = (dt == 0) ? 3 : 1;
            break;
    }
}

int main() {
    draw_board();
    move_ships();
    draw_board();

    return 0;
}