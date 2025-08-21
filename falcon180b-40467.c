//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define STOP 4

#define MOVE_DELAY 100 // milliseconds

int main() {
    int direction = STOP;
    int x = 0, y = 0;

    srand(time(NULL));

    while (1) {
        switch (direction) {
            case UP:
                printf("Romeo, move up to Juliet.\n");
                y--;
                break;
            case DOWN:
                printf("Romeo, move down to Juliet.\n");
                y++;
                break;
            case LEFT:
                printf("Romeo, move left to Juliet.\n");
                x--;
                break;
            case RIGHT:
                printf("Romeo, move right to Juliet.\n");
                x++;
                break;
            case STOP:
                printf("Romeo, stop and admire Juliet.\n");
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        system("clear");
        printf("Romeo's location: (%d, %d)\n", x, y);

        if (x == 0 && y == 0) {
            printf("Romeo has reached Juliet.\n");
            break;
        }

        usleep(MOVE_DELAY * 1000);

        direction = rand() % 5; // random direction
    }

    return 0;
}