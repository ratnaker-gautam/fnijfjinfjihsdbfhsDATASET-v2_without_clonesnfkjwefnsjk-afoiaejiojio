//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI 3.1415926535897932384626

typedef struct {
    int x;
    int y;
} Point;

Point drone_position;
Point target_position;

void init_drone_position() {
    drone_position.x = rand() % 10000;
    drone_position.y = rand() % 10000;
}

void init_target_position() {
    target_position.x = rand() % 10000;
    target_position.y = rand() % 10000;
}

void move_drone(int dx, int dy) {
    drone_position.x += dx;
    drone_position.y += dy;
}

void draw_drone() {
    printf("Drone is at (%d, %d)\n", drone_position.x, drone_position.y);
}

void move_to_target() {
    int dx = target_position.x - drone_position.x;
    int dy = target_position.y - drone_position.y;
    int distance = sqrt(dx * dx + dy * dy);
    if (distance < 100) {
        printf("Drone has reached the target!\n");
        exit(0);
    }
    move_drone(dx / distance * 10, dy / distance * 10);
}

int main() {
    srand(time(NULL));
    init_drone_position();
    init_target_position();
    draw_drone();
    while (1) {
        move_to_target();
        usleep(100000);
    }
    return 0;
}