//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 1
#define MAX_SPEED 10
#define MIN_SPEED 1
#define RADIUS 5

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} vehicle;

void init() {
    system("clear");
    printf("Remote Control Vehicle Simulation\n");
    printf("Press 'w' to move forward\n");
    printf("Press's' to move backward\n");
    printf("Press 'a' to turn left\n");
    printf("Press 'd' to turn right\n");
    printf("Press 'q' to quit\n");
}

void draw_vehicle(vehicle v) {
    int x = v.x - RADIUS;
    int y = v.y - RADIUS;
    for (int i = 0; i < RADIUS * 2; i++) {
        for (int j = 0; j < RADIUS * 2; j++) {
            if (i == j) {
                printf("*");
            } else if (i + j == RADIUS * 2 - 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(vehicle *v, int key) {
    switch (key) {
        case 'w':
            v->speed = (v->speed < MAX_SPEED)? v->speed + 1 : MAX_SPEED;
            v->direction = 0;
            break;
        case's':
            v->speed = (v->speed > MIN_SPEED)? v->speed - 1 : MIN_SPEED;
            v->direction = 180;
            break;
        case 'a':
            v->direction = 90;
            break;
        case 'd':
            v->direction = 270;
            break;
        case 'q':
            exit(0);
        default:
            break;
    }
}

int main() {
    vehicle v = {0, HEIGHT / 2, MIN_SPEED, 0};
    init();
    while (1) {
        draw_vehicle(v);
        move_vehicle(&v, getchar());
        usleep(1000000 / SPEED);
    }
    return 0;
}