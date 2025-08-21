//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define G 9.81 // Gravity acceleration
#define PI 3.14159265358979323846

typedef struct {
    double x, y, angle, angle_velocity, length, mass;
} pendulum;

void update(pendulum *p) {
    double theta = p->angle, theta_new, angle_change, angular_acceleration;
    double force = -p->mass * G * sin(theta);

    // Apply angular acceleration and update angle
    angle_change = p->angle_velocity + (force / p->mass) * 0.01;
    theta_new = theta + angle_change * 0.01;

    // Update position
    p->x += cos(theta) * p->length * angle_change;
    p->y += sin(theta) * p->length * angle_change;

    // Update velocity
    p->angle_velocity += angular_acceleration;

    p->angle = theta_new;
}

int main() {
    pendulum p = {0};

    // Set initial conditions
    p.length = 1.0;
    p.mass = 0.1;
    p.angle = PI / 4; // 45 degrees
    p.angle_velocity = 0;

    srand(time(NULL));

    printf("Welcome to the Relaxing Pendulum Simulation!\n");
    printf("Press 'w' to slightly lift the pendulum, 's' to let it go.\n");

    while (1) {
        int input = getchar();

        switch (input) {
            case 'w':
                p.y += 0.01;
                break;
            case 's':
                p.angle_velocity = 0.1;
                break;
            case '\n':
                usleep(100000); // Debounce
                continue;
            default:
                break;
        }

        update(&p);
        printf("\033[2J"); // Clear console
        printf("x: %.2f, y: %.2f, angle: %.2f degrees\n", p.x, p.y, p.angle * 180 / PI);
        fflush(stdout);
        usleep(10000);
    }

    return 0;
}