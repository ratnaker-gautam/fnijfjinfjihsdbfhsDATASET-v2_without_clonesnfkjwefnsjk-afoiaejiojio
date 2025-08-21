//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int map[10][10] = {0};
    int x = 0, y = 0;
    int dx = 0, dy = -1;
    int steps = 0;
    while (1) {
        system("clear");
        for (int i = 0; i < 10; ++i) {
            for (int j = 0; j < 10; ++j) {
                if (map[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("Steps: %d\n", steps);
        if (map[x][y] == 1) {
            dx = (rand() % 2)? -1 : 1;
            dy = (rand() % 2)? -1 : 1;
        }
        x += dx;
        y += dy;
        if (x < 0) {
            x = 9;
        }
        if (x >= 10) {
            x = 0;
        }
        if (y < 0) {
            y = 9;
        }
        if (y >= 10) {
            y = 0;
        }
        if (map[x][y] == 1) {
            map[x][y] = 0;
            ++steps;
        } else {
            map[x][y] = 1;
        }
        usleep(100000);
    }
    return 0;
}