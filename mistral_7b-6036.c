//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI M_PI

typedef struct {
    double mass;
    double length;
    double angle;
    double angular_velocity;
    double force_constant;
} Pendulum;

void update(Pendulum* pendulum) {
    double angular_acceleration = -pendulum->force_constant * pendulum->angle / pendulum->length;
    pendulum->angular_velocity += angular_acceleration;
    pendulum->angle += pendulum->angular_velocity * PI / 180;
}

int main() {
    srand(time(NULL));

    Pendulum pendulum = {
        0.1, // mass
        1.0, // length
        0.0, // angle
        0.0, // angular_velocity
        1.0   // force_constant
    };

    double time_step = 0.001;
    double time = 0.0;

    while (time < 10.0) {
        update(&pendulum);
        time += time_step;

        printf("\033[2J"); // Clear terminal screen
        printf("Time: %.2f\n", time);
        printf("Angle: %.2f degrees\n", pendulum.angle * 180 / PI);
        printf("Angular Velocity: %.2f degrees/s\n", pendulum.angular_velocity * 180 / PI);
        printf("\n");

        usleep(time_step * 1000000); // Sleep for one time step in microseconds
    }

    return 0;
}