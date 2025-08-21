//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 8
#define PLANET_NAMES_LEN 20
#define DAYS_PER_YEAR 365

typedef struct {
    char name[PLANET_NAMES_LEN];
    double distance_from_sun;
    double orbital_period;
    double current_position;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.39, 88, 0},
    {"Venus", 0.72, 225, 0},
    {"Earth", 1.00, 365, 0},
    {"Mars", 1.52, 687, 0},
    {"Jupiter", 5.20, 4332, 0},
    {"Saturn", 9.58, 10759, 0},
    {"Uranus", 19.18, 30685, 0},
    {"Neptune", 30.07, 60184, 0}
};

void print_planet_info(Planet planet) {
    printf("Name: %s\n", planet.name);
    printf("Distance from the sun: %.2lf AU\n", planet.distance_from_sun);
    printf("Orbital period: %.2lf Earth years\n", planet.orbital_period / DAYS_PER_YEAR);
    printf("Current position: %.2lf AU\n\n", planet.current_position);
}

void update_planet_positions(double time_elapsed) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].current_position += planets[i].distance_from_sun * time_elapsed / planets[i].orbital_period;
        if (planets[i].current_position > 2 * planets[i].distance_from_sun) {
            planets[i].current_position -= 2 * planets[i].distance_from_sun;
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Solar System Simulation!\n\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        print_planet_info(planets[i]);
    }

    double time_elapsed = 0;
    while (1) {
        system("clear");
        printf("Time elapsed: %lf seconds\n\n", time_elapsed);

        for (int i = 0; i < NUM_PLANETS; i++) {
            print_planet_info(planets[i]);
        }

        update_planet_positions(time_elapsed);
        time_elapsed += 1;

        usleep(1000000); // Sleep for 1 second
    }

    return 0;
}