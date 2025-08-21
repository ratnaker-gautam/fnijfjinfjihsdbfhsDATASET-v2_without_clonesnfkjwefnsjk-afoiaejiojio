//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define DRONE_SIZE 3

void draw_drone(int x, int y) {
    printf("\x1B[1;1H");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i >= y && i < y + DRONE_SIZE && j >= x && j < x + DRONE_SIZE) {
                printf("\x1B[32m\x1B[1;1H");
            } else {
                printf("\x1B[0m ");
            }
        }
        printf("\n");
    }
}

void move_drone(int dx, int dy) {
    system("clear");
    draw_drone(0, 0);
    usleep(500000);
    for (int i = 0; i < dy; i++) {
        draw_drone(0, i);
        usleep(500000);
    }
    for (int i = 0; i < dx; i++) {
        draw_drone(i, dy);
        usleep(500000);
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % (WIDTH - DRONE_SIZE) + 1;
    int y = rand() % (HEIGHT - DRONE_SIZE) + 1;
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;

    draw_drone(x, y);

    while (1) {
        move_drone(dx, dy);
        dx = rand() % 3 - 1;
        dy = rand() % 3 - 1;
        usleep(1000000);
    }

    return 0;
}