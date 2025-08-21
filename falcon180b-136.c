//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
    int turn_speed;
} Vehicle;

void draw_vehicle(Vehicle v, int color) {
    int i;
    for (i = 0; i < v.speed; i++) {
        printf("\033[1;%d;%dH", v.x + i, v.y);
        printf("\033[2K");
    }
    printf("\033[1;%d;%dH", v.x, v.y);
    printf("\033[2K");
}

void move_vehicle(Vehicle* v, int speed, int direction, int turn_speed) {
    int dx = cos(direction * PI / 180);
    int dy = sin(direction * PI / 180);
    int turn_dx = cos(turn_speed * PI / 180);
    int turn_dy = sin(turn_speed * PI / 180);

    v->x += dx * speed;
    v->y += dy * speed;

    v->direction += turn_dx * speed;
    v->direction %= 360;
    v->direction += turn_dy * speed;
    v->direction %= 360;

    if (v->x < 0) {
        v->x = 0;
        v->direction += 90;
    }
    if (v->x >= 80) {
        v->x = 79;
        v->direction -= 90;
    }
    if (v->y < 0) {
        v->y = 0;
    }
    if (v->y >= 24) {
        v->y = 23;
    }
}

int main() {
    srand(time(NULL));

    int speed = rand() % 6 + 1;
    int direction = rand() % 360;
    int turn_speed = rand() % 6 + 1;

    Vehicle v = {0, 0, speed, direction, turn_speed};

    int i;
    for (i = 0; i < 80; i++) {
        draw_vehicle(v, 32);
        move_vehicle(&v, speed, direction, turn_speed);
        usleep(100000);
    }

    return 0;
}