//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cryptic
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant

int main() {
    double x1, y1, v1x, v1y, t;
    double x2, y2, v2x, v2y, t2;
    double x3, y3, v3x, v3y, t3;

    x1 = 1.0; y1 = 1.0; v1x = 0.0; v1y = 0.0;
    x2 = 2.0; y2 = 2.0; v2x = 0.0; v2y = 0.0;
    x3 = 3.0; y3 = 3.0; v3x = 0.0; v3y = 0.0;

    printf("Initial position and velocity of particle 1:\n");
    printf("x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", x1, y1, v1x, v1y);

    printf("Initial position and velocity of particle 2:\n");
    printf("x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", x2, y2, v2x, v2y);

    printf("Initial position and velocity of particle 3:\n");
    printf("x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", x3, y3, v3x, v3y);

    printf("Time step: 0.1\n");

    for (t = 0.0; t <= 10.0; t += 0.1) {
        v1x = v1x + (G * x2 / (pow(x1 - x2, 2) + pow(y1 - y2, 2))) * t;
        v1y = v1y + (G * y2 / (pow(x1 - x2, 2) + pow(y1 - y2, 2))) * t;

        v2x = v2x + (G * x3 / (pow(x2 - x3, 2) + pow(y2 - y3, 2))) * t;
        v2y = v2y + (G * y3 / (pow(x2 - x3, 2) + pow(y2 - y3, 2))) * t;

        v3x = v3x + (G * x1 / (pow(x3 - x1, 2) + pow(y3 - y1, 2))) * t;
        v3y = v3y + (G * y1 / (pow(x3 - x1, 2) + pow(y3 - y1, 2))) * t;

        x1 = x1 + v1x * t;
        y1 = y1 + v1y * t;

        x2 = x2 + v2x * t;
        y2 = y2 + v2y * t;

        x3 = x3 + v3x * t;
        y3 = y3 + v3y * t;

        printf("Time = %.2f\n", t);
        printf("Particle 1:\n");
        printf("x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", x1, y1, v1x, v1y);

        printf("Particle 2:\n");
        printf("x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", x2, y2, v2x, v2y);

        printf("Particle 3:\n");
        printf("x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", x3, y3, v3x, v3y);

        printf("\n");
    }

    return 0;
}