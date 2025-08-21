//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORLD_SIZE 10
#define MAX_RESOURCES 100
#define MIN_RESOURCES 10
#define MAX_POPULATION 100
#define MIN_POPULATION 10

typedef struct {
    int resources;
    int population;
    int x;
    int y;
} Settlement;

Settlement settlements[WORLD_SIZE][WORLD_SIZE];

void initialize_world() {
    // Seed the random number generator
    srand(time(NULL));

    // Create settlements
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            settlements[i][j].resources = rand() % (MAX_RESOURCES - MIN_RESOURCES) + MIN_RESOURCES;
            settlements[i][j].population = rand() % (MAX_POPULATION - MIN_POPULATION) + MIN_POPULATION;
            settlements[i][j].x = i;
            settlements[i][j].y = j;
        }
    }
}

void print_world() {
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            printf("%d/%d ", settlements[i][j].resources, settlements[i][j].population);
        }
        printf("\n");
    }
}

void update_world() {
    // Loop through each settlement
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            // Get the current settlement
            Settlement *settlement = &settlements[i][j];

            // Calculate the change in resources
            int delta_resources = 0;

            // Add resources from the settlement's own production
            delta_resources += settlement->resources / 10;

            // Add resources from trade with neighboring settlements
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WORLD_SIZE && j + l >= 0 && j + l < WORLD_SIZE) {
                        Settlement *neighbor = &settlements[i + k][j + l];
                        delta_resources += neighbor->resources / 100;
                    }
                }
            }

            // Calculate the change in population
            int delta_population = 0;

            // Add population from the settlement's own growth
            delta_population += settlement->population / 10;

            // Add population from migration from neighboring settlements
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WORLD_SIZE && j + l >= 0 && j + l < WORLD_SIZE) {
                        Settlement *neighbor = &settlements[i + k][j + l];
                        delta_population += neighbor->population / 100;
                    }
                }
            }

            // Update the settlement's resources and population
            settlement->resources += delta_resources;
            settlement->population += delta_population;

            // Check if the settlement has run out of resources
            if (settlement->resources <= 0) {
                // The settlement has run out of resources and will die
                settlement->population = 0;
            }

            // Check if the settlement has reached its maximum population
            if (settlement->population > MAX_POPULATION) {
                // The settlement has reached its maximum population and will no longer grow
                delta_population = 0;
            }
        }
    }
}

int main() {
    // Initialize the world
    initialize_world();

    // Print the world
    print_world();

    // Update the world
    update_world();

    // Print the world
    print_world();

    return 0;
}