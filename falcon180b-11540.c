//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

#define SPEED 5

int main() {
    int direction, speed;
    int x, y, x_speed, y_speed;
    int map[10][10];

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            map[i][j] = rand() % 2;
        }
    }

    x = 0;
    y = 0;
    x_speed = 0;
    y_speed = 0;

    while (1) {
        system("clear");
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (map[i][j] == 0) {
                    printf("  ");
                } else {
                    printf("██");
                }
            }
            printf("\n");
        }
        printf("Vehicle position: (%d, %d)\n", x, y);

        direction = rand() % 4;
        speed = rand() % (SPEED + 1);

        if (direction == UP) {
            y_speed = speed;
        } else if (direction == DOWN) {
            y_speed = -speed;
        } else if (direction == LEFT) {
            x_speed = -speed;
        } else {
            x_speed = speed;
        }

        x += x_speed;
        y += y_speed;

        if (x < 0) {
            x = 0;
        } else if (x >= 10) {
            x = 9;
        }

        if (y < 0) {
            y = 0;
        } else if (y >= 10) {
            y = 9;
        }

        if (map[y][x] == 0) {
            map[y][x] = 1;
        }

        usleep(100000);
    }

    return 0;
}