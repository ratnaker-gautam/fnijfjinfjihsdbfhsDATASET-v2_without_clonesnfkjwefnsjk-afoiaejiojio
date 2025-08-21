//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 3
#define TURN_RADIUS 2
#define TURN_SPEED 1

typedef struct {
    int x, y;
    int dir;
} vehicle_t;

void draw_vehicle(vehicle_t *v) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (i == v->x && j == v->y) {
                printf("@");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(vehicle_t *v, int dx, int dy) {
    v->x += dx;
    v->y += dy;
}

void turn_vehicle(vehicle_t *v, int angle) {
    v->dir += angle;
    v->dir = (v->dir + 360) % 360;
}

int main() {
    srand(time(NULL));
    vehicle_t v = {0, 0, 0};
    int key;

    while (1) {
        system("clear");
        draw_vehicle(&v);
        printf("Press W/A/S/D to move, Q/E to turn.\n");
        key = getchar();
        if (key == 'w' || key == 'W') {
            move_vehicle(&v, 0, -SPEED);
        } else if (key == 'a' || key == 'A') {
            move_vehicle(&v, -SPEED, 0);
        } else if (key =='s' || key == 'S') {
            move_vehicle(&v, 0, SPEED);
        } else if (key == 'd' || key == 'D') {
            move_vehicle(&v, SPEED, 0);
        } else if (key == 'q' || key == 'Q') {
            turn_vehicle(&v, TURN_SPEED);
        } else if (key == 'e' || key == 'E') {
            turn_vehicle(&v, -TURN_SPEED);
        } else if (key == 27) {
            break;
        }
    }

    return 0;
}