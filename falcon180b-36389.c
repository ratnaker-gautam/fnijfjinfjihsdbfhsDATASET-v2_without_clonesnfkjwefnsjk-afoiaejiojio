//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    srand(time(NULL));
    int x = rand() % 100;
    int y = rand() % 100;
    int dx = rand() % 10 - 5;
    int dy = rand() % 10 - 5;
    int speed = rand() % 10 + 1;

    while (1) {
        system("clear");
        printf("Vehicle Position: (%d,%d)\n", x, y);
        printf("Vehicle Speed: %d\n", speed);
        printf("Vehicle Direction: (%d,%d)\n", dx, dy);
        printf("Press any key to change direction...\n");
        getchar();

        int new_dx = rand() % 10 - 5;
        int new_dy = rand() % 10 - 5;

        if (new_dx == 0 && new_dy == 0) {
            continue;
        }

        dx = new_dx;
        dy = new_dy;

        if (dx == 0 && dy!= 0) {
            if (dy > 0) {
                printf("Vehicle is moving up...\n");
            } else {
                printf("Vehicle is moving down...\n");
            }
        } else if (dx!= 0 && dy == 0) {
            if (dx > 0) {
                printf("Vehicle is moving right...\n");
            } else {
                printf("Vehicle is moving left...\n");
            }
        } else {
            printf("Vehicle is moving diagonally...\n");
        }

        x += dx;
        y += dy;

        if (x < 0 || x >= 100 || y < 0 || y >= 100) {
            printf("Vehicle has reached the edge of the screen.\n");
            break;
        }

        usleep(1000000 / speed);
    }

    return 0;
}