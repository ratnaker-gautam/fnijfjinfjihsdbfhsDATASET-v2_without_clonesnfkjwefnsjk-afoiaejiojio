//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 10
#define TURN_RATE 10
#define TURN_DELAY 10

typedef struct {
    int x, y;
} Point;

void move(Point* p) {
    if (p->x < WIDTH - 1) {
        p->x += SPEED;
    } else {
        p->x = 0;
        p->y += TURN_RATE;
        if (p->y >= HEIGHT - 1) {
            p->y = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    Point car = {0, 0};
    int direction = 1;
    int delay = rand() % TURN_DELAY + 1;

    while (1) {
        system("clear");
        for (int i = 0; i < WIDTH; i++) {
            printf("%c", 219);
        }
        printf("\n");
        for (int i = 0; i < HEIGHT; i++) {
            printf("%c", 196);
            for (int j = 0; j < WIDTH - 2; j++) {
                printf("%c", 205);
            }
            printf("%c", 188);
        }
        printf("\n");

        move(&car);

        if (delay-- == 0) {
            direction =!direction;
            delay = rand() % TURN_DELAY + 1;
        }

        if (direction) {
            printf("%c[A", 27);
        } else {
            printf("%c[B", 27);
        }
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}