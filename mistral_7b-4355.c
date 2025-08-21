//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define constants
#define NUM_PLANETS 10
#define NUM_ALIENS 1000
#define PROBABILITY_OF_DETECTION 0.5
#define MIN_PROBABILITY_OF_INVASION 0.2
#define MAX_PROBABILITY_OF_INVASION 0.9
#define AVERAGE_ALIENS_PER_PLANET 5

// Define structures
typedef struct {
    int id;
    int aliens_detected;
} Planet;

// Define functions
void initialize_planets(Planet planets[NUM_PLANETS]);
void generate_aliens(int *aliens, int num_aliens);
void calculate_invasion_probability(Planet planets[NUM_PLANETS]);
void print_results(Planet planets[NUM_PLANETS]);

int main() {
    srand(time(NULL)); // Seed random number generator

    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    int aliens[NUM_ALIENS];
    generate_aliens(aliens, NUM_ALIENS);

    calculate_invasion_probability(planets);

    print_results(planets);

    return 0;
}

void initialize_planets(Planet planets[NUM_PLANETS]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].id = i + 1;
        planets[i].aliens_detected = 0;
    }
}

void generate_aliens(int *aliens, int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i] = rand() % NUM_PLANETS;
    }
}

void calculate_invasion_probability(Planet planets[NUM_PLANETS]) {
    int num_planets_with_aliens = 0;

    for (int i = 0; i < NUM_PLANETS; i++) {
        if (planets[i].aliens_detected > 0) {
            num_planets_with_aliens++;
        }
    }

    double probability_of_invasion = MIN_PROBABILITY_OF_INVASION +
                                     (MAX_PROBABILITY_OF_INVASION - MIN_PROBABILITY_OF_INVASION) *
                                     (double) num_planets_with_aliens / NUM_PLANETS;

    printf("Probability of invasion: %.2f\n", probability_of_invasion);

    for (int i = 0; i < NUM_PLANETS; i++) {
        double probability_of_invasion_for_planet = MIN_PROBABILITY_OF_INVASION +
                                                  (MAX_PROBABILITY_OF_INVASION - MIN_PROBABILITY_OF_INVASION) *
                                                  ((double) planets[i].aliens_detected / AVERAGE_ALIENS_PER_PLANET);

        planets[i].aliens_detected += (int) (PROBABILITY_OF_DETECTION * pow(probability_of_invasion_for_planet, 2) *
                                              (NUM_ALIENS / NUM_PLANETS));
    }
}

void print_results(Planet planets[NUM_PLANETS]) {
    printf("\nResults:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: %d aliens detected\n", planets[i].id, planets[i].aliens_detected);
    }
}