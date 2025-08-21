//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} body;

body earth, moon;

int main() {
    // Initialize bodies
    earth.mass = 5.972e24;
    earth.x = 0.0;
    earth.y = 0.0;
    earth.z = 0.0;
    
    moon.mass = 7.347e22;
    moon.x = 1.0;
    moon.y = 0.0;
    moon.z = 0.0;

    // Gravity simulation
    double dx = 0.01;
    double dt = dx / (earth.mass * moon.mass);

    for (int i = 0; i < 1000; i++) {
        moon.x += dx * cos(earth.x + moon.x + moon.y + moon.z + dt);
        moon.y += dx * sin(earth.x + moon.x + moon.y + moon.z + dt);
        moon.z += dx * sinh(earth.x + moon.x + moon.y + moon.z + dt);
        
        earth.x += dx * cos(moon.x + earth.x + earth.y + earth.z + dt);
        earth.y += dx * sin(moon.x + earth.x + earth.y + earth.z + dt);
        earth.z += dx * sinh(moon.x + earth.x + earth.y + earth.z + dt);
        
        if (moon.x * moon.x + moon.y * moon.y + moon.z * moon.z > 1.0) {
            printf("Moon collided with Earth!\n");
            exit(0);
        }

        if (earth.x * earth.x + earth.y * earth.y + earth.z * earth.z > 1.0) {
            printf("Earth collided with Moon!\n");
            exit(0);
        }

        printf("%lf,%lf,%lf,%lf\n", moon.x, moon.y, moon.z, earth.x);
    }

    return 0;
}