//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_SAMPLES 10000

typedef struct {
    char name[50];
    int distance; // in light years
    int population; // billions
    double intelligence_rate; // scale of 0 to 1
} Planet;

typedef struct {
    Planet planets[MAX_PLANETS];
    int count;
} Galaxy;

double calculate_probability(int population, double intelligence_rate, int distance) {
    double base_probability = (population * intelligence_rate) / (double)(distance + 1);
    // Scale the probability between 0 and 1
    double scaled_probability = base_probability > 1.0 ? 1.0 : base_probability;
    return scaled_probability;
}

void populate_planets(Galaxy *galaxy) {
    const char *names[] = {
        "Zorak", "Xelphor", "Qintara", "Draxon", "Kylara",
        "Torvax", "Jinnok", "Phalire", "Kozmara", "Grimath"
    };

    srand(time(0));

    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(galaxy->planets[i].name, sizeof(galaxy->planets[i].name), "%s", names[i]);
        galaxy->planets[i].distance = rand() % 1000 + 1; // Random distance between 1 to 1000 light years
        galaxy->planets[i].population = (rand() % 10) + 1; // Random population between 1 to 10 billions
        galaxy->planets[i].intelligence_rate = (double)(rand() % 100) / 100.0; // Random intelligence rate between 0.0 to 1.0
    }
    galaxy->count = MAX_PLANETS;
}

void print_planet_info(Galaxy *galaxy) {
    printf("\n--- Planet Information ---\n");
    printf("%-20s %-10s %-15s %-15s\n", "Planet Name", "Distance", "Population", "Intelligence Rate");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < galaxy->count; i++) {
        printf("%-20s %-10d %-15d %-15.2f\n",
            galaxy->planets[i].name,
            galaxy->planets[i].distance,
            galaxy->planets[i].population,
            galaxy->planets[i].intelligence_rate);
    }
}

void analyze_invasion_probability(Galaxy *galaxy) {
    double total_probability = 0.0;

    for (int i = 0; i < galaxy->count; i++) {
        double prob = calculate_probability(galaxy->planets[i].population,
                                            galaxy->planets[i].intelligence_rate,
                                            galaxy->planets[i].distance);
        printf("Invasion probability for %s: %.2f\n", galaxy->planets[i].name, prob);
        total_probability += prob;
    }

    printf("\n--- Average Invasion Probability ---\n");
    printf("Average probability: %.2f\n", total_probability / galaxy->count);
}

int main() {
    Galaxy galaxy;
    populate_planets(&galaxy);
    print_planet_info(&galaxy);
    analyze_invasion_probability(&galaxy);

    return 0;
}