//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: invasive
#include <stdio.h>
#include <math.h>

#define PI 3.14159265

int main() {
    int i, j, k;
    float r;
    float x, y, z;
    float r_sun;
    float g;

    printf("This program simulates the gravity of the planets in our solar system\n");
    printf("The Earth is at the origin of the coordinate system\n");
    printf("The Sun is at (0,0,1)\n");

    for (i = 0; i < 8; i++) {
        printf("Planet %d: ", i + 1);
        for (j = 0; j < 8; j++) {
            printf("%2.2f ", i + 1 * (j + 1));
        }
        printf("\n");
    }

    printf("The Earth has a mass of 5.97e24 kg\n");
    printf("The Sun has a mass of 1.99e30 kg\n");
    printf("The distance between the Earth and the Sun is 1.5e11 meters\n");
    printf("The Earth has a radius of 6.37e6 meters\n");
    printf("The Sun has a radius of 6.96e8 meters\n");
    printf("The gravitational constant is 6.67e-11 m^3/kg/s^2\n");
    printf("The acceleration due to gravity on Earth is 9.81 m/s^2\n");
    printf("The acceleration due to gravity on the Moon is 1.62 m/s^2\n");
    printf("The acceleration due to gravity on Mars is 3.71 m/s^2\n");
    printf("The acceleration due to gravity on Jupiter is 24.79 m/s^2\n");
    printf("The acceleration due to gravity on Saturn is 10.44 m/s^2\n");
    printf("The acceleration due to gravity on Uranus is 8.87 m/s^2\n");
    printf("The acceleration due to gravity on Neptune is 11.15 m/s^2\n");
    printf("The acceleration due to gravity on Pluto is 0.62 m/s^2\n");

    r_sun = 1.0;
    r = 1.0;
    g = 6.67e-11 * 1e11 * 1e11;
    for (k = 0; k < 500; k++) {
        x = r * cos(k * PI / 250);
        y = r * sin(k * PI / 250);
        z = r_sun - r;
        printf("%.2f %.2f %.2f %.2f\n", x, y, z, g * (r_sun * r_sun - r * r));
    }

    return 0;
}