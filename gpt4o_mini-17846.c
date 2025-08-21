//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 696340.0 // in km
#define AU 149597870.7 // in km

typedef struct {
    char name[10];
    double distance; // Distance from Sun in AU
    double radius;   // Radius in km
    double orbit_speed; // km/s
    double angle;    // Current angle in orbit (in radians)
} Planet;

void initializePlanets(Planet planets[]) {
    // Populate planet data
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39; planets[0].radius = 2439.7; planets[0].orbit_speed = 47.87; planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72; planets[1].radius = 6051.8; planets[1].orbit_speed = 35.02; planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.0; planets[2].radius = 6371.0; planets[2].orbit_speed = 29.78; planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52; planets[3].radius = 3389.5; planets[3].orbit_speed = 24.07; planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20; planets[4].radius = 69911.0; planets[4].orbit_speed = 13.07; planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58; planets[5].radius = 58232.0; planets[5].orbit_speed = 9.69; planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22; planets[6].radius = 25362.0; planets[6].orbit_speed = 6.81; planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.05; planets[7].radius = 24622.0; planets[7].orbit_speed = 5.43; planets[7].angle = 0.0;
}

void updatePlanetPosition(Planet *p, double time) {
    // Update the angle based on the orbit speed and time
    p->angle += (p->orbit_speed / AU) * (time / 1000); // Convert speed to AU/s and multiply by time in seconds
    if (p->angle > 2 * M_PI) { p->angle -= 2 * M_PI; }
}

void drawSolarSystem(Planet planets[]) {
    printf("\n--- Solar System Simulation ---\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * AU * cos(planets[i].angle);
        double y = planets[i].distance * AU * sin(planets[i].angle);
        printf("Planet: %s | Position: (%.2f, %.2f) | Distance from Sun (km): %.2f\n", planets[i].name, x, y, planets[i].distance * AU);
    }
    printf("\n--------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    printf("Welcome to the Solar System Simulation!\n");
    for (int time_step = 0; time_step < 10000; time_step += 1000) {
        printf("Time: %d seconds\n", time_step);
        drawSolarSystem(planets);

        // Update positions
        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePlanetPosition(&planets[i], time_step);
        }

        sleep(1);
    }
    printf("End of simulation.\n");
    return 0;
}