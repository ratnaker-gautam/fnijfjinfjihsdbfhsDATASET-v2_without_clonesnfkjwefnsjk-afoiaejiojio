//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 50
#define ORBIT_RADIUS 100
#define PLANET_NUM 8
#define DELAY 50000

typedef struct {
    const char *name;
    double distance_from_sun; // In units
    double angle; // In radians
    double speed; // Angular speed in radians per time unit
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 57.91, 0.0, 0.241};
    planets[1] = (Planet){"Venus", 108.21, 0.0, 0.615};
    planets[2] = (Planet){"Earth", 149.60, 0.0, 1.0};
    planets[3] = (Planet){"Mars", 227.92, 0.0, 1.881};
    planets[4] = (Planet){"Jupiter", 778.57, 0.0, 11.86};
    planets[5] = (Planet){"Saturn", 1433.53, 0.0, 29.46};
    planets[6] = (Planet){"Uranus", 2872.46, 0.0, 84.01};
    planets[7] = (Planet){"Neptune", 4495.06, 0.0, 164.79};
}

void draw_system(const Planet planets[]) {
    system("clear"); // Clear the console
    printf("      ☉  (Sun)\n");
    
    for (int i = 0; i < PLANET_NUM; i++) {
        // Calculate planet's position based on angle and distance
        double x = planets[i].distance_from_sun * cos(planets[i].angle);
        double y = planets[i].distance_from_sun * sin(planets[i].angle);
        
        // Print the planet name with its calculated position
        printf("%s is at (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    
    fflush(stdout);
}

void update_orbits(Planet planets[]) {
    for (int i = 0; i < PLANET_NUM; i++) {
        planets[i].angle += planets[i].speed * M_PI / 180; // Update angle
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Reset angle after a full orbit
        }
    }
}

int main() {
    Planet planets[PLANET_NUM];
    initialize_planets(planets);

    while (1) {
        draw_system(planets);
        update_orbits(planets);
        usleep(DELAY); // Introduced a delay to visualize the movement
    }

    return 0;
}