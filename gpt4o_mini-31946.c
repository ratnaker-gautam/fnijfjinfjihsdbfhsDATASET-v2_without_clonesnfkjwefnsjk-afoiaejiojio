//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLANETS 50
#define MAX_ALIENS 100
#define PROBABILITY_THRESHOLD 0.5

typedef struct {
    char name[30];
    double distance; // in light years
    double likelihood; // probability of invasion
} Planet;

typedef struct {
    char species[30];
    int count; // Number of aliens
} AlienSpecies;

Planet planets[MAX_PLANETS];
AlienSpecies aliens[MAX_ALIENS];

double random_double() {
    return (double)rand() / (double)RAND_MAX;
}

void initialize_planets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet_%02d", i + 1);
        planets[i].distance = (double)(rand() % 100 + 1); // Random distance between 1 and 100 light years
        planets[i].likelihood = random_double(); // Random likelihood between 0 and 1
    }
}

void initialize_aliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        sprintf(aliens[i].species, "Alien_Species_%02d", i + 1);
        aliens[i].count = rand() % 50 + 1; // Random count between 1 and 50
    }
}

void simulate_invasion() {
    printf("\n=== ALIEN INVASION SIMULATION ===\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        if (planets[i].likelihood > PROBABILITY_THRESHOLD) {
            printf("Invasion detected on %s (Distance: %.2f light years, Likelihood: %.2f)\n",
                   planets[i].name, planets[i].distance, planets[i].likelihood);
            int alien_idx = rand() % MAX_ALIENS;
            printf("Invasive Species: %s (Count: %d)\n", aliens[alien_idx].species, aliens[alien_idx].count);
        } else {
            printf("No invasion on %s (Distance: %.2f light years, Likelihood: %.2f)\n",
                   planets[i].name, planets[i].distance, planets[i].likelihood);
        }
    }
    printf("=== SIMULATION COMPLETE ===\n");
}

void provide_report() {
    printf("\n=== REPORT OF PLANETS AND INVASION LIKELIHOOD ===\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet: %s, Distance: %.2f light years, Probability of Invasion: %.2f\n",
               planets[i].name, planets[i].distance, planets[i].likelihood);
    }
    printf("=== END OF REPORT ===\n");
}

int main() {
    srand(time(NULL));

    initialize_planets();
    initialize_aliens();

    simulate_invasion();
    provide_report();

    return 0;
}