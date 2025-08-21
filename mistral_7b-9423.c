//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, angle;
} position;

void update_position(position *pos, double delta_time, double speed, double turn_rate) {
    double dx, dy, dangle;

    dx = speed * cos(pos->angle) * delta_time;
    dy = speed * sin(pos->angle) * delta_time;
    dangle = turn_rate * delta_time;

    pos->x += dx;
    pos->y += dy;
    pos->angle += dangle;
}

void print_position(position pos) {
    printf("Position: (%lf, %lf), Angle: %lf degrees\n", pos.x, pos.y, pos.angle * 180.0 / PI);
}

int main() {
    position car;
    double delta_time = 0.01;
    double speed = 5.0;
    double turn_rate = 30.0;

    srand(time(NULL));

    car.x = 0.0;
    car.y = 0.0;
    car.angle = 0.0;

    for (int i = 0; i < 500; ++i) {
        update_position(&car, delta_time, speed, turn_rate);

        // Add some randomness to the car's movement
        car.x += (double) rand() / RAND_MAX * 0.1 - 0.05;
        car.y += (double) rand() / RAND_MAX * 0.1 - 0.05;

        printf("Frame %d:\n", i);
        print_position(car);

        // Simulate user input
        if (getchar() == 'w')
            speed += 1.0;
        if (getchar() == 's')
            speed -= 1.0;
        if (getchar() == 'a')
            turn_rate -= 10.0;
        if (getchar() == 'd')
            turn_rate += 10.0;
    }

    return 0;
}