//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define EARTH_RADIUS 6371 // Earth's radius in km
#define EARTH_MASS 5.97e24 // Earth's mass in kg
#define SUN_MASS 1.989e30 // Sun's mass in kg
#define SUN_RADIUS 695700 // Sun's radius in km
#define JUPITER_MASS 1.899e27 // Jupiter's mass in kg
#define JUPITER_RADIUS 71,492 // Jupiter's radius in km
#define MERCURY_MASS 3.3011e23 // Mercury's mass in kg
#define MERCURY_RADIUS 2,440 // Mercury's radius in km
#define MARS_MASS 6.4171e23 // Mars's mass in kg
#define MARS_RADIUS 3,397 // Mars's radius in km
#define SATURN_MASS 5.6845e26 // Saturn's mass in kg
#define SATURN_RADIUS 58,232 // Saturn's radius in km
#define URANUS_MASS 8.681e25 // Uranus's mass in kg
#define URANUS_RADIUS 25,362 // Uranus's radius in km
#define NEPTUNE_MASS 1.0246e26 // Neptune's mass in kg
#define NEPTUNE_RADIUS 24,764 // Neptune's radius in km

double distance(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    srand(time(NULL));
    double earth_x = 0;
    double earth_y = 0;
    double sun_x = 0;
    double sun_y = 0;
    double jupiter_x = 0;
    double jupiter_y = 0;
    double mercury_x = 0;
    double mercury_y = 0;
    double mars_x = 0;
    double mars_y = 0;
    double saturn_x = 0;
    double saturn_y = 0;
    double uranus_x = 0;
    double uranus_y = 0;
    double neptune_x = 0;
    double neptune_y = 0;
    double dt = 0.001;

    while (1) {
        // Earth
        earth_x = 0;
        earth_y = 0;

        // Sun
        sun_x = distance(earth_x, earth_y, 0, 0) / SUN_RADIUS;
        sun_y = 0;

        // Jupiter
        jupiter_x = distance(earth_x, earth_y, 5.2, 0) / JUPITER_RADIUS;
        jupiter_y = 0;

        // Mercury
        mercury_x = distance(earth_x, earth_y, 0.4, 0) / MERCURY_RADIUS;
        mercury_y = 0;

        // Mars
        mars_x = distance(earth_x, earth_y, 1.5, 0) / MARS_RADIUS;
        mars_y = 0;

        // Saturn
        saturn_x = distance(earth_x, earth_y, 9.5, 0) / SATURN_RADIUS;
        saturn_y = 0;

        // Uranus
        uranus_x = distance(earth_x, earth_y, 19.2, 0) / URANUS_RADIUS;
        uranus_y = 0;

        // Neptune
        neptune_x = distance(earth_x, earth_y, 30, 0) / NEPTUNE_RADIUS;
        neptune_y = 0;

        // Calculate velocities
        earth_x += dt * (SUN_MASS / (EARTH_MASS * EARTH_MASS + SUN_MASS * SUN_MASS)) * (sun_x - earth_x);
        earth_y += dt * (SUN_MASS / (EARTH_MASS * EARTH_MASS + SUN_MASS * SUN_MASS)) * (sun_y - earth_y);
        jupiter_x += dt * (JUPITER_MASS / (SUN_MASS * SUN_MASS)) * (sun_x - jupiter_x);
        jupiter_y += dt * (JUPITER_MASS / (SUN_MASS * SUN_MASS)) * (sun_y - jupiter_y);
        mercury_x += dt * (MERCURY_MASS / (SUN_MASS * SUN_MASS)) * (sun_x - mercury_x);
        mercury_y += dt * (MERCURY_MASS / (SUN_MASS * SUN_MASS)) * (sun_y - mercury_y);
        mars_x += dt * (MARS_MASS / (SUN_MASS * SUN_MASS)) * (sun_x - mars_x);
        mars_y += dt * (MARS_MASS / (SUN_MASS * SUN_MASS)) * (sun_y - mars_y);
        saturn_x += dt * (SATURN_MASS / (SUN_MASS * SUN_MASS)) * (sun_x - saturn_x);
        saturn_y += dt * (SATURN_MASS / (SUN_MASS * SUN_MASS)) * (sun_y - saturn_y);
        uranus_x += dt * (URANUS_MASS / (SUN_MASS * SUN_MASS)) * (sun_x - uranus_x);
        uranus_y += dt * (URANUS_MASS / (SUN_MASS * SUN_MASS)) * (sun_y - uranus_y);
        neptune_x += dt * (NEPTUNE_MASS / (SUN_MASS * SUN_MASS)) * (sun_x - neptune_x);
        neptune_y += dt * (NEPTUNE_MASS / (SUN_MASS * SUN_MASS)) * (sun_y - neptune_y);

        // Draw planets
        printf("+--------+--------+--------+\n");
        printf("|        |        |        |\n");
        printf("|    Earth   |    Sun   |    Jupiter   |\n");
        printf("|___________|___________|___________|\n");
        printf("|    %10.4f |  %10.4f |  %10.4f |\n", earth_x, sun_x, jupiter_x);
        printf("|___________|___________|___________|\n");
        printf("|    Mercury   |    Mars   |    Saturn   |\n");
        printf("|___________|___________|___________|\n");
        printf("|    %10.4f |  %10.4f |  %10.4f |\n", mercury_x, mars_x, saturn_x);
        printf("|___________|___________|___________|\n");
        printf("|    Uranus   |    Neptune   |\n");
        printf("|___________|___________|\n");
        printf("|    %10.4f |  %10.4f |\n", uranus_x, neptune_x);

        // Calculate next frame
        dt *= 0.995;
    }

    return 0;
}