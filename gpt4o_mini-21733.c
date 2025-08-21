//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLANETS 100
#define MAX_INHABITANTS 1000

typedef struct {
    char name[50];
    int inhabitants;
    float invasion_probability;
} Planet;

Planet planets[MAX_PLANETS];
int planet_count = 0;

// Function prototypes
void populate_planets();
void calculate_probabilities();
void display_results();
float random_float(float min, float max);

int main() {
    printf("Welcome to the Alien Invasion Probability Calculator\n");
    printf("---------------------------------------------------\n");

    // Seed random number generator
    srand(time(NULL));

    // Populate planets with random data
    populate_planets();

    // Calculate invasion probabilities for each planet
    calculate_probabilities();

    // Display the results
    display_results();

    return 0;
}

// Populate planets with random names and inhabitants
void populate_planets() {
    const char *names[] = {
        "Zyphor", "Valxian", "Aquaris", "Nebulon", "Pyrath",
        "Galaxon", "Tauris", "Mythara", "Orbitron", "Celestra"
    };
    
    int name_count = sizeof(names) / sizeof(names[0]);
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s_%d", names[i % name_count], i + 1);
        planets[i].inhabitants = rand() % MAX_INHABITANTS + 1; // Random inhabitants between 1 and MAX_INHABITANTS
        planet_count++;
    }
}

// Calculate invasion probabilities based on inhabitants
void calculate_probabilities() {
    for (int i = 0; i < planet_count; i++) {
        float base_probability = 0.5; // Assume base probability for invasions
        float adjustment = (float)planets[i].inhabitants / MAX_INHABITANTS; // Adjust based on the number of inhabitants
        planets[i].invasion_probability = base_probability * adjustment;

        // Adding randomness to the invasion probability
        planets[i].invasion_probability += random_float(-0.1, 0.1);
        
        // Ensure the probability is between 0 and 1
        if (planets[i].invasion_probability < 0) {
            planets[i].invasion_probability = 0;
        } else if (planets[i].invasion_probability > 1) {
            planets[i].invasion_probability = 1;
        }
    }
}

// Display the planets and their invasion probabilities
void display_results() {
    printf("\nPlanet Invasion Probabilities:\n");
    printf("---------------------------------------------------\n");
    printf("%-20s %-15s %-20s\n", "Planet Name", "Inhabitants", "Invasion Probability");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < planet_count; i++) {
        printf("%-20s %-15d %-20.4f\n", planets[i].name, planets[i].inhabitants, planets[i].invasion_probability);
    }
}

// Generate a random float between min and max
float random_float(float min, float max) {
    return min + (rand() / (RAND_MAX / (max - min)));
}