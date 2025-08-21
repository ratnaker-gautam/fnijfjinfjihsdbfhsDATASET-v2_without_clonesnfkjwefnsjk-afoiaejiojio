//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100

typedef struct {
    char name[50];
    int population;
    int size; // measured in square kilometers
    int technology_level; // 1 to 10
} Planet;

void initialize_planet(Planet *p, const char *name, int population, int size, int tech_level) {
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->population = population;
    p->size = size;
    p->technology_level = tech_level;
}

float calculate_invasion_probability(Planet p) {
    float base_probability = 0.1; // Base probability of invasion
    float population_factor = p.population / 1e6; // Treat population in millions
    float size_factor = p.size / 1e6; // Treat size in millions of square kilometers
    float tech_factor = (11 - p.technology_level) * 0.1; // Higher tech level reduces probability

    float probability = base_probability * (1 + population_factor) / (size_factor + 1) * (1 + tech_factor);

    return probability < 1.0 ? probability : 1.0; // Clamp probability at 1.0
}

void display_planet_info(Planet p) {
    printf("Planet Name: %s\n", p.name);
    printf("Population: %d\n", p.population);
    printf("Size: %d sq km\n", p.size);
    printf("Technology Level: %d\n", p.technology_level);
}

void generate_random_planets(Planet planets[], int count) {
    const char *names[] = {"Zyphor", "Tarion", "Dalar", "Felosia", "Korath", "Nexus", "Mystral", "Vorath", "Xeloria", "Galthron"};
    
    srand(time(NULL));

    for(int i = 0; i < count; i++) {
        const char *name = names[rand() % 10];
        int population = (rand() % 20000000) + 1000000; // Random population from 1M to 20M
        int size = (rand() % 5000000) + 100000; // Random size from 100K to 5M sq km
        int tech_level = (rand() % 10) + 1; // Tech level from 1 to 10

        initialize_planet(&planets[i], name, population, size, tech_level);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int planet_count = 10;

    generate_random_planets(planets, planet_count);

    printf("Alien Invasion Probability Calculator\n");
    printf("======================================\n");

    for(int i = 0; i < planet_count; i++) {
        display_planet_info(planets[i]);
        float invasion_probability = calculate_invasion_probability(planets[i]);
        printf("Invasion Probability: %.2f%%\n", invasion_probability * 100);
        printf("--------------------------------------\n");
    }

    // Calculate average invasion probability
    float total_probability = 0.0;
    for(int i = 0; i < planet_count; i++) {
        total_probability += calculate_invasion_probability(planets[i]);
    }
    float average_probability = total_probability / planet_count;
    
    printf("Average Invasion Probability across all planets: %.2f%%\n", average_probability * 100);

    return 0;
}