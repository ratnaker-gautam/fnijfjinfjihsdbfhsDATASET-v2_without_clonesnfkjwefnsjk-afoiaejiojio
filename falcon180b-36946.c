//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 1
#define DELAY 10000

void draw_vehicle(int x, int y) {
    printf("\x1b[H\x1b[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("\x1b[41m\x1b[37m#\x1b[0m");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int dir = rand() % 4;

    while (1) {
        system("clear");
        draw_vehicle(x, y);

        switch (dir) {
            case 0:
                x--;
                break;
            case 1:
                y++;
                break;
            case 2:
                x++;
                break;
            case 3:
                y--;
                break;
        }

        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            dir = rand() % 4;
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        usleep(DELAY);
    }

    return 0;
}