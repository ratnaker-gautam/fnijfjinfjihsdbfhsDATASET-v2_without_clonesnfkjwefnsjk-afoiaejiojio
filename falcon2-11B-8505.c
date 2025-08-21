//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int direction;
} Position;

void move(Position* pos, int xDist, int yDist) {
    pos->x += xDist;
    pos->y += yDist;
    pos->direction = (pos->direction + 1) % 4;
}

void turn(Position* pos, int turnDist) {
    switch (pos->direction) {
        case 0:
            pos->x -= turnDist;
            break;
        case 1:
            pos->x += turnDist;
            break;
        case 2:
            pos->y += turnDist;
            break;
        case 3:
            pos->y -= turnDist;
            break;
    }
}

int main() {
    srand(time(NULL));

    Position pos = {0, 0, rand() % 4};
    int xDist = 1 + rand() % 10;
    int yDist = 1 + rand() % 10;
    int turnDist = 1 + rand() % 10;

    while (1) {
        move(&pos, xDist, yDist);
        turn(&pos, turnDist);
        printf("Robot position: (%d, %d), direction: %d\n", pos.x, pos.y, pos.direction);
        turnDist += rand() % 10;
        xDist += rand() % 10;
        yDist += rand() % 10;
        if (xDist == 0 && yDist == 0 && turnDist == 0)
            break;
    }

    return 0;
}