//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <math.h>

const double PI = 3.14159265359;

struct planet {
    double mass;
    double radius;
    double x;
    double y;
    double z;
};

int main() {
    struct planet earth, moon, sun;
    double dt, t, force, dist, r2, x1, y1, x2, y2, mag, accel, mag2, mag3, mag4;

    // Initialize planets
    earth.mass = 5.972e24;
    earth.radius = 6371;
    earth.x = 0;
    earth.y = 0;
    earth.z = 0;

    moon.mass = 7.347e22;
    moon.radius = 1738;
    moon.x = 384400;
    moon.y = 599100;
    moon.z = 599100;

    sun.mass = 1.989e30;
    sun.radius = 695700;
    sun.x = 0;
    sun.y = 0;
    sun.z = 0;

    // Initial velocity
    moon.x = 1;
    moon.y = 0;
    moon.z = 0;

    // Calculate distance between planets
    dist = hypot(moon.x - earth.x, moon.y - earth.y);

    // Calculate gravitational force
    force = (earth.mass * moon.mass) / pow(dist, 2);

    // Calculate acceleration due to gravity
    accel = force / moon.mass;

    // Calculate new velocity
    t = 0;
    while (t <= 1000) {
        moon.x += accel * cos(t) * dt;
        moon.y += accel * sin(t) * dt;

        // Update position
        earth.x += moon.x * dt;
        earth.y += moon.y * dt;

        // Update distance
        dist = hypot(moon.x - earth.x, moon.y - earth.y);

        // Update force
        force = (earth.mass * moon.mass) / pow(dist, 2);

        // Update acceleration
        accel = force / moon.mass;

        // Update time
        t += dt;
    }

    printf("Earth's final position: (%f, %f)\n", earth.x, earth.y);
    printf("Moon's final position: (%f, %f)\n", moon.x, moon.y);

    return 0;
}