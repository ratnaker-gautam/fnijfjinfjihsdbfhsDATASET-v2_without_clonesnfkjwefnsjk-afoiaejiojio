//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_TECH_LEVEL 10
#define MAX_VIOLENCE 10

typedef struct {
    char name[50];
    int tech_level;       // Technology level (1-10)
    int violence_index;   // Violence index (1-10)
    double distance;      // Distance from Earth in light-years
} Planet;

Planet universe[MAX_PLANETS];
int num_planets = 0;

// Function to initialize a planet
void initialize_planet(char* name, int tech_level, int violence_index, double distance) {
    if (num_planets < MAX_PLANETS) {
        snprintf(universe[num_planets].name, sizeof(universe[num_planets].name), "%s", name);
        universe[num_planets].tech_level = tech_level;
        universe[num_planets].violence_index = violence_index;
        universe[num_planets].distance = distance;
        num_planets++;
    } else {
        printf("Maximum number of planets reached. Cannot add more!\n");
    }
}

// Function to calculate the invasion probability
double calculate_invasion_probability(Planet planet) {
    double probability = 0.0;

    probability += (planet.tech_level / (double)MAX_TECH_LEVEL) * 0.5;  // Tech level increases probability
    probability += (planet.violence_index / (double)MAX_VIOLENCE) * 0.3; // Violence index increases probability
    probability -= (1.0 / (planet.distance + 1)) * 0.2; // Distance decreases probability

    // Ensure probability is within 0-1 range
    if (probability < 0) probability = 0;
    if (probability > 1) probability = 1;

    return probability * 100; // Returning as percentage
}

// Function to display the probability for each planet
void display_probabilities() {
    printf("\nInvasion Probability Report\n");
    printf("---------------------------\n");
    for (int i = 0; i < num_planets; i++) {
        double probability = calculate_invasion_probability(universe[i]);
        printf("Planet: %s | Tech Level: %d | Violence Index: %d | Distance: %.2f light-years | Invasion Probability: %.2f%%\n",
               universe[i].name, universe[i].tech_level, universe[i].violence_index, universe[i].distance, probability);
    }
}

// Function to run the simulation
void run_simulation() {
    printf("Welcome to the Galactic Invasion Probability Simulator!\n");
    srand(time(NULL)); // Seed for random number generation

    // Initialize random planets
    for (int i = 0; i < 10; i++) {
        char name[50];
        snprintf(name, sizeof(name), "Planet_%d", i + 1);
        int tech_level = rand() % MAX_TECH_LEVEL + 1; // 1 to 10
        int violence_index = rand() % MAX_VIOLENCE + 1; // 1 to 10
        double distance = (double)(rand() % 100 + 1); // 1 to 100 light-years
        initialize_planet(name, tech_level, violence_index, distance);
    }

    display_probabilities();
}

int main() {
    run_simulation();
    return 0;
}