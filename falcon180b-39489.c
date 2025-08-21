//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4
#define STOP 5

typedef struct {
    int x, y;
    int dir;
    int speed;
} vehicle_t;

vehicle_t vehicle = { 0, 0, STOP, 0 };

void draw_vehicle(void) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            if ((vehicle.dir & (1 << (i * 2 + j))) == 0) {
                printf("  ");
            } else {
                printf("##");
            }
        }
        printf("\n");
    }
}

void move_vehicle(int key) {
    switch (key) {
        case UP:
            vehicle.y--;
            vehicle.dir &= ~(1 << 0);
            vehicle.dir |= (1 << 2);
            break;
        case DOWN:
            vehicle.y++;
            vehicle.dir &= ~(1 << 2);
            vehicle.dir |= (1 << 0);
            break;
        case LEFT:
            vehicle.x--;
            vehicle.dir &= ~(1 << 1);
            vehicle.dir |= (1 << 3);
            break;
        case RIGHT:
            vehicle.x++;
            vehicle.dir &= ~(1 << 3);
            vehicle.dir |= (1 << 1);
            break;
        case STOP:
            vehicle.speed = 0;
            break;
    }
}

int main() {
    int key;
    srand(time(NULL));

    system("clear");

    while (1) {
        draw_vehicle();

        key = rand() % 6;
        move_vehicle(key);

        usleep(100000);
    }

    return 0;
}