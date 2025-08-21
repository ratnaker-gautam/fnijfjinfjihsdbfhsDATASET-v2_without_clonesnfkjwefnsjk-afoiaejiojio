//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char *name;
    float distance; // distance from the sun in medieval leagues
    float speed;    // speed of orbit in leagues per day
    float position; // current position in orbit
} Planet;

void print_sky(Planet planets[]) {
    printf("\n    .'  *   .'  *   .''  *   .\n");
    printf("  .' *     .' * .      *  .   '.\n");
    printf(" *   *  .  * .   .  *      *   * .\n");
    printf("    ,---.                                      \n");
    printf("   /     |   The Celestial Sphere of the Realm  \n");
    printf("  |  *   |  *  *   |  *  *   |  *            \n");
    printf("   \\     |                                   \n");
    printf("    '---'                                     \n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf(" * %s is at position %.2f leagues from the Sun, orbiting at %.2f leagues/day *\n", 
               planets[i].name, planets[i].position, planets[i].speed);
    }
    printf("\n");
}

void update_orbit(Planet *planet) {
    planet->position += planet->speed;
    if(planet->position >= planet->distance) {
        planet->position = 0; // Reset position after completing orbit
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 30.0, 1.5, 0.0},
        {"Venus", 50.0, 1.0, 0.0},
        {"Earth", 70.0, 0.8, 0.0},
        {"Mars", 90.0, 0.5, 0.0},
        {"Jupiter", 200.0, 0.3, 0.0},
        {"Saturn", 250.0, 0.2, 0.0},
        {"Uranus", 300.0, 0.1, 0.0},
        {"Neptune", 350.0, 0.05, 0.0}
    };

    while (1) {
        print_sky(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i]);
        }
        usleep(1000000); // Sleep for 1 second to simulate time passing in this grand realm
    }
    
    return 0;
}