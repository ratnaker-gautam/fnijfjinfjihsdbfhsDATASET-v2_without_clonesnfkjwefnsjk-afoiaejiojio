//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 2
#define SPACE_SIZE 40

typedef struct {
    const char* name;
    double distance; // distance from the sun in units
    double angle; // current angle in degrees
    double speed; // speed of revolution in degrees per update
} Planet;

// Function to initialize the planets
void initPlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 3.0, 0.0, 4.74};  // Speed in degrees
    planets[1] = (Planet){"Venus",   6.0, 0.0, 3.5};
    planets[2] = (Planet){"Earth",   8.0, 0.0, 2.6};
    planets[3] = (Planet){"Mars",    10.0, 0.0, 2.1};
    planets[4] = (Planet){"Jupiter", 15.0, 0.0, 1.3};
    planets[5] = (Planet){"Saturn",  18.0, 0.0, 1.0};
    planets[6] = (Planet){"Uranus",  22.0, 0.0, 0.7};
    planets[7] = (Planet){"Neptune", 25.0, 0.0, 0.5};
}

// Function to draw the Solar System
void drawSolarSystem(Planet planets[]) {
    char space[SPACE_SIZE][SPACE_SIZE];
    // Initialize space with empty spaces
    for (int i = 0; i < SPACE_SIZE; i++) {
        for (int j = 0; j < SPACE_SIZE; j++) {
            space[i][j] = ' ';
        }
    }

    // Calculate and place the sun
    int sunX = SPACE_SIZE / 2;
    int sunY = SPACE_SIZE / 2;
    for (int i = -SUN_RADIUS; i <= SUN_RADIUS; i++) {
        for (int j = -SUN_RADIUS; j <= SUN_RADIUS; j++) {
            if (i * i + j * j <= SUN_RADIUS * SUN_RADIUS) {
                space[sunY + i][sunX + j] = 'O'; // Sun
            }
        }
    }

    // Calculate positions of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        int planetX = sunX + (int)(planets[i].distance * cos(planets[i].angle * M_PI / 180.0));
        int planetY = sunY + (int)(planets[i].distance * sin(planets[i].angle * M_PI / 180.0));

        if (planetX >= 0 && planetX < SPACE_SIZE && planetY >= 0 && planetY < SPACE_SIZE) {
            space[planetY][planetX] = '*'; // Planet
        }
    }

    // Display the space
    system("clear");
    for (int i = 0; i < SPACE_SIZE; i++) {
        for (int j = 0; j < SPACE_SIZE; j++) {
            printf("%c", space[i][j]);
        }
        printf("\n");
    }
}

// Function to update planet positions
void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed; // Increment angle
        if (planets[i].angle >= 360.0) {  // Loop back if angle exceeds 360 degrees
            planets[i].angle -= 360.0;
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initPlanets(planets); // Initialize planets

    while (1) {
        drawSolarSystem(planets); // Draw Solar System
        updatePlanets(planets);  // Update planets' positions
        usleep(200000);          // Sleep for a while to slow down the output
    }

    return 0;
}