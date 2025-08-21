//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 10
#define PLANET_RADIUS 5
#define NUM_PLANETS 8
#define SPACE 50
#define ORBIT_RADIUS_MULTIPLIER 10

typedef struct {
    char name[20];
    float distanceFromSun;
    float angle;
    float speed;
} Planet;

void initPlanets(Planet planets[]) {
    const char *names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    float distances[NUM_PLANETS] = {30, 40, 50, 60, 70, 80, 90, 100};
    float speeds[NUM_PLANETS] = {0.24, 0.615, 1.0, 1.88, 11.86, 29.46, 84.01, 164.8};

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distanceFromSun = distances[i];
        planets[i].angle = (float)(rand() % 360); // Random initial angle
        planets[i].speed = speeds[i];
    }
}

void drawSolarSystem(Planet planets[], int time) {
    printf("\033[H\033[J"); // Clear the console

    // Draw the Sun
    printf("Sun: ");
    for (int i = 0; i < SUN_RADIUS; i++) printf("*");
    printf("\n\n");

    // Draw planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distanceFromSun * cos(planets[i].angle * M_PI / 180);
        float y = planets[i].distanceFromSun * sin(planets[i].angle * M_PI / 180);

        // Draw orbit
        printf("%s Orbit: ", planets[i].name);
        for (int j = 0; j < (SPACE + (int)planets[i].distanceFromSun); j++) {
            if (j == (int)planets[i].distanceFromSun) {
                printf("o");
            } else {
                printf("-");
            }
        }
        printf("\n");
        
        // Calculate new angle
        planets[i].angle += planets[i].speed; // Update angle based on speed
        if (planets[i].angle >= 360) planets[i].angle -= 360; // Keep angle within 0-359
    }
    
    // for a better visualization delay 0.1 s
    usleep(100000);
}

int main() {
    srand(time(NULL)); // Initialize random seed
    Planet planets[NUM_PLANETS];
    initPlanets(planets);

    printf("Welcome to the Shocked Simulation of the Solar System!\n");
    printf("Watch the cosmic dance unfold before your eyes!\n");

    while (1) {
        drawSolarSystem(planets, 0);
    }

    return 0;
}