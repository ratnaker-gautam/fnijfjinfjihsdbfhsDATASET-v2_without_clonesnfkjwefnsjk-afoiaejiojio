//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: realistic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} planet;

typedef struct {
    planet earth;
    planet mars;
    planet jupiter;
} solar_system;

solar_system create_solar_system() {
    solar_system ss;
    ss.earth.mass = 5.972e24;
    ss.earth.x = 0.0;
    ss.earth.y = 0.0;
    ss.earth.z = 0.0;
    ss.mars.mass = 6.39e23;
    ss.mars.x = 1.524e11;
    ss.mars.y = 2.439e11;
    ss.mars.z = 1.666e10;
    ss.jupiter.mass = 1.898e27;
    ss.jupiter.x = 5.202e11;
    ss.jupiter.y = 1.327e11;
    ss.jupiter.z = 2.772e10;
    return ss;
}

void print_solar_system(solar_system ss) {
    printf("Earth: %f, %f, %f\n", ss.earth.x, ss.earth.y, ss.earth.z);
    printf("Mars: %f, %f, %f\n", ss.mars.x, ss.mars.y, ss.mars.z);
    printf("Jupiter: %f, %f, %f\n", ss.jupiter.x, ss.jupiter.y, ss.jupiter.z);
}

void simulate_solar_system(solar_system ss, double dt) {
    double dx, dy, dz;
    double x, y, z;
    double mass;
    double g;
    double x_earth, y_earth, z_earth;
    double x_mars, y_mars, z_mars;
    double x_jupiter, y_jupiter, z_jupiter;

    g = 9.80665;

    for (int i = 0; i < 1000000; i++) {
        for (int j = 0; j < 3; j++) {
            mass = ss.earth.mass + ss.mars.mass + ss.jupiter.mass;
            dx = 0.0;
            dy = 0.0;
            dz = 0.0;
            x = 0.0;
            y = 0.0;
            z = 0.0;

            for (int k = 0; k < 3; k++) {
                x = ss.earth.x + dx;
                y = ss.earth.y + dy;
                z = ss.earth.z + dz;

                dx = -g / mass * (x - ss.earth.x) * ss.earth.mass / ss.earth.mass;
                dy = -g / mass * (y - ss.earth.y) * ss.earth.mass / ss.earth.mass;
                dz = -g / mass * (z - ss.earth.z) * ss.earth.mass / ss.earth.mass;

                if (k == j) {
                    ss.earth.x = x;
                    ss.earth.y = y;
                    ss.earth.z = z;
                }

                x = ss.mars.x + dx;
                y = ss.mars.y + dy;
                z = ss.mars.z + dz;

                dx = -g / mass * (x - ss.mars.x) * ss.mars.mass / ss.mars.mass;
                dy = -g / mass * (y - ss.mars.y) * ss.mars.mass / ss.mars.mass;
                dz = -g / mass * (z - ss.mars.z) * ss.mars.mass / ss.mars.mass;

                if (k == j) {
                    ss.mars.x = x;
                    ss.mars.y = y;
                    ss.mars.z = z;
                }

                x = ss.jupiter.x + dx;
                y = ss.jupiter.y + dy;
                z = ss.jupiter.z + dz;

                dx = -g / mass * (x - ss.jupiter.x) * ss.jupiter.mass / ss.jupiter.mass;
                dy = -g / mass * (y - ss.jupiter.y) * ss.jupiter.mass / ss.jupiter.mass;
                dz = -g / mass * (z - ss.jupiter.z) * ss.jupiter.mass / ss.jupiter.mass;

                if (k == j) {
                    ss.jupiter.x = x;
                    ss.jupiter.y = y;
                    ss.jupiter.z = z;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    solar_system ss = create_solar_system();
    printf("Initial positions:\n");
    print_solar_system(ss);
    simulate_solar_system(ss, 0.01);
    printf("\nFinal positions:\n");
    print_solar_system(ss);
    return 0;
}