//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

void moveForward(Point* p) {
    p->x += 5;
    p->y += 5;
}

void moveBackward(Point* p) {
    p->x -= 5;
    p->y -= 5;
}

void turnRight(Point* p) {
    p->x += 10;
    p->y -= 10;
}

void turnLeft(Point* p) {
    p->x -= 10;
    p->y += 10;
}

int main() {
    Point rc;
    rc.x = 0;
    rc.y = 0;

    while (1) {
        printf("Enter command (fw/bk/rt/lt): ");
        char command[5];
        fgets(command, 4, stdin);

        switch (command[0]) {
            case 'f':
                moveForward(&rc);
                break;
            case 'b':
                moveBackward(&rc);
                break;
            case 'r':
                turnRight(&rc);
                break;
            case 'l':
                turnLeft(&rc);
                break;
            default:
                printf("Invalid command.\n");
        }
    }

    return 0;
}