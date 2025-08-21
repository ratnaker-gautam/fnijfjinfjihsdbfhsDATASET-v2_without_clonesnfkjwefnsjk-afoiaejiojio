//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

int main(void) {
    srand(time(NULL));

    int x = rand() % 100;
    int y = rand() % 100;
    int speed = rand() % 10 + 1;
    int direction = rand() % 4;

    while(1) {
        switch(direction) {
            case 0: // Up
                if(y > 0) {
                    y -= speed;
                } else {
                    direction = rand() % 4;
                }
                break;
            case 1: // Right
                if(x < 99) {
                    x += speed;
                } else {
                    direction = rand() % 4;
                }
                break;
            case 2: // Down
                if(y < 99) {
                    y += speed;
                } else {
                    direction = rand() % 4;
                }
                break;
            case 3: // Left
                if(x > 0) {
                    x -= speed;
                } else {
                    direction = rand() % 4;
                }
                break;
        }

        printf("Robot is at (%d,%d) moving at %d steps per second.\n", x, y, speed);
        fflush(stdout);
        usleep(1000000 / speed);
    }

    return 0;
}