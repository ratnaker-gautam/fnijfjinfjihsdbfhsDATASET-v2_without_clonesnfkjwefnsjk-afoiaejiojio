//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: thoughtful
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1
#define ORBIT_SCALE 10

typedef struct {
    char name[20];
    double distance;  // Distance from the sun in arbitrary units
    double angle;     // Current angle in radians
    double speed;     // Speed of orbiting in radians per second
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with their distances from the sun and speeds
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39 * ORBIT_SCALE;
    planets[0].speed = 4.74;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72 * ORBIT_SCALE;
    planets[1].speed = 3.5;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.0 * ORBIT_SCALE;
    planets[2].speed = 2.98;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52 * ORBIT_SCALE;
    planets[3].speed = 2.41;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.2 * ORBIT_SCALE;
    planets[4].speed = 1.31;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58 * ORBIT_SCALE;
    planets[5].speed = 0.97;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22 * ORBIT_SCALE;
    planets[6].speed = 0.68;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.05 * ORBIT_SCALE;
    planets[7].speed = 0.54;
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * TIME_STEP;
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Wrap the angle
        }
    }
}

void draw_solar_system(Planet planets[]) {
    printf("\033[2J"); // Clear the screen
    printf("\033[H");  // Move cursor to the top left corner

    // Draw the Sun at the center
    printf("    *     \n"); // Representation of the Sun
    printf("   ***    \n");
    printf("  *****   \n");
    printf(" ********  \n");
    printf("   ***    \n"); // Sun representation
    printf("    *     \n\n");

    // Draw planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].distance * cos(planets[i].angle));
        int y = (int)(planets[i].distance * sin(planets[i].angle));

        // Positioning relative to the Sun
        printf("%s: ", planets[i].name);
        for (int j = 0; j < x + ORBIT_SCALE; j++) {
            putchar(' ');
        }
        putchar('*'); // Representation of the planet
        putchar('\n');
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        update_planets(planets);
        draw_solar_system(planets);
        usleep(100000); // Sleep for 0.1 seconds to create animation effect
    }

    return 0;
}