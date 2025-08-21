//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// surrealist GPS navigation simulation

int main() {
    srand(time(NULL));
    int x, y, dx, dy;
    int map[100][100];

    // initialize map with random numbers
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            map[i][j] = rand() % 10;
        }
    }

    // set starting position
    x = rand() % 100;
    y = rand() % 100;

    // surrealist navigation algorithm
    while (1) {
        dx = rand() % 3 - 1;
        dy = rand() % 3 - 1;

        if (map[x][y] == 0 && dx!= 0 && dy!= 0) {
            printf("You have reached your destination.\n");
            break;
        }

        if (dx == 0 && dy == 0) {
            printf("You are lost in a dreamlike landscape.\n");
        } else {
            printf("You are moving %d steps to the %s.\n", abs(dx) + abs(dy), (dx == 0 && dy!= 0)? "left or right" : (dy == 0 && dx!= 0)? "up or down" : "diagonally");
        }

        x += dx;
        y += dy;

        if (x < 0 || x >= 100 || y < 0 || y >= 100) {
            printf("You have fallen off the edge of reality.\n");
            break;
        }

        if (map[x][y] == -1) {
            printf("You have encountered an obstacle.\n");
            break;
        }
    }

    return 0;
}