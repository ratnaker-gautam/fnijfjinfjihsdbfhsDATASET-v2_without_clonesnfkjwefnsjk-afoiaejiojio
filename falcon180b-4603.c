//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 5
#define DELAY 100000

char map[HEIGHT][WIDTH];
int carX = 0, carY = 0, direction = 0;

void drawMap() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Car: %c\n", 219);
}

void moveCar(int key) {
    switch (key) {
        case 'w':
        case 'W':
            if (direction!= 1) {
                direction = 0;
            }
            break;
        case's':
        case 'S':
            if (direction!= 3) {
                direction = 2;
            }
            break;
        case 'a':
        case 'A':
            if (direction!= 2) {
                direction = 1;
            }
            break;
        case 'd':
        case 'D':
            if (direction!= 0) {
                direction = 3;
            }
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2;
        }
    }
    carX = rand() % (WIDTH - 1) + 1;
    carY = rand() % (HEIGHT - 1) + 1;
    direction = rand() % 4;
    while (1) {
        drawMap();
        int key = getchar();
        moveCar(key);
        usleep(DELAY);
    }
    return 0;
}