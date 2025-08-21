//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define SPEED 10
#define DELAY 100

void draw_map(char map[HEIGHT][WIDTH]) {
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
}

int main() {
    srand(time(NULL));
    char map[HEIGHT][WIDTH] = { {0} };
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                map[i][j] = 1;
            }
        }
    }
    draw_map(map);

    int x = 0, y = 0;
    int dx = 0, dy = 0;

    while (1) {
        draw_map(map);
        printf("Current position: (%d, %d)\n", x, y);

        if (map[y][x] == 1) {
            printf("Collision!\n");
            return 0;
        }

        char key = getchar();
        if (key == 'w' || key == 'W') {
            dy = -SPEED;
        } else if (key =='s' || key == 'S') {
            dy = SPEED;
        } else if (key == 'a' || key == 'A') {
            dx = -SPEED;
        } else if (key == 'd' || key == 'D') {
            dx = SPEED;
        }

        x += dx * SPEED * DELAY / 1000;
        y += dy * SPEED * DELAY / 1000;

        if (x < 0) {
            x = WIDTH - 1;
        } else if (x >= WIDTH) {
            x = 0;
        }

        if (y < 0) {
            y = HEIGHT - 1;
        } else if (y >= HEIGHT) {
            y = 0;
        }

        usleep(DELAY * 1000);
    }

    return 0;
}