//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    float x, y, angle;
} vehicle;

void move_vehicle(vehicle* v, float speed, float angle_change) {
    float old_x = v->x;
    float old_y = v->y;

    v->angle += angle_change;
    v->x += speed * cos(v->angle);
    v->y += speed * sin(v->angle);

    printf("New position: (%f, %f)\n", v->x, v->y);
    printf("Old position: (%f, %f)\n", old_x, old_y);
}

int main() {
    srand(time(NULL));

    vehicle car;
    car.x = 0;
    car.y = 0;
    car.angle = 0;

    float speed = 10.0;
    float angle_change = 0.1;

    int counter = 0;

    while (1) {
        move_vehicle(&car, speed, angle_change);

        if (counter % 10 == 0) {
            angle_change *= -1; // reverse direction every 10 steps
        }

        counter++;

        if (rand() % 100 < 5) { // 5% chance of random obstacle appearing
            float x = rand() % 10 + 1;
            float y = rand() % 10 + 1;
            printf("Obstacle at (%f, %f)\n", x, y);

            if (sqrtf((x - car.x) * (x - car.x) + (y - car.y) * (y - car.y)) < 5) { // collide with obstacle
                printf("Crash!\n");
                break;
            }
        }

        usleep(100000); // sleep for 100ms
    }

    return 0;
}