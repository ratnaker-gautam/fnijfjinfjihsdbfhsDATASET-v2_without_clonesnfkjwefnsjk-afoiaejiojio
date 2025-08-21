//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance; // Distance from the start point in light years
    char description[256];
} Planet;

void create_planet(Planet *planet, const char *name, float distance, const char *description) {
    strncpy(planet->name, name, MAX_NAME_LENGTH);
    planet->distance = distance;
    strncpy(planet->description, description, 256);
}

void display_planet(const Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Distance from Origin: %.2f light years\n", planet->distance);
    printf("Description: %s\n", planet->description);
}

void travel_to_planet(const Planet *planet) {
    printf("\nInitiating travel sequence to %s...\n", planet->name);
    printf("Estimating travel time...\n");
    int time_taken = (int)(planet->distance * 0.5); // Assume 0.5 light years per hour
    for (int i = 0; i <= 10; i++) {
        printf("Traveling: %d%% complete...\n", i * 10);
        usleep(500000); // Sleep for 0.5 seconds
    }
    printf("Arrived at %s after %d hours\n", planet->name, time_taken);
}

void explore_planet(const Planet *planet) {
    printf("\nExploring the depths of %s...\n", planet->name);
    printf("Planet Exploration: %s\n", planet->description);
    srand(time(0)); // Seed random number generator
    printf("Encountered creatures: %d\n", rand() % 5 + 1); // Random number of creatures from 1 to 5
}

void intergalactic_adventure() {
    Planet galaxy[MAX_PLANETS];

    // Create sample planets for the adventure
    create_planet(&galaxy[0], "Azura Prime", 4.5, "A shimmering blue world with crystalline oceans.");
    create_planet(&galaxy[1], "Xenon 7", 10.2, "A gas giant with fierce storms and a vibrant atmosphere.");
    create_planet(&galaxy[2], "Helios Core", 1.8, "A small, rocky planet with intense heat and volcanic activity.");
    create_planet(&galaxy[3], "Veil Nebula", 6.3, "A mysterious planet wrapped in cosmic dust with strange forces.");
    create_planet(&galaxy[4], "Thalor IX", 12.0, "An ancient world with ruins of an advanced civilization.");
    
    printf("Welcome to the Intergalactic Adventure!\n");
    printf("You will travel through the stars and explore distant planets.\n");
    printf("---------------------------------------------------------\n");

    for (int i = 0; i < MAX_PLANETS; i++) {
        display_planet(&galaxy[i]);
        char choice;
        printf("\nDo you wish to travel to %s? (y/n): ", galaxy[i].name);
        scanf(" %c", &choice);
        
        if (choice == 'y') {
            travel_to_planet(&galaxy[i]);
            explore_planet(&galaxy[i]);
        } else {
            printf("Decided not to travel to %s.\n", galaxy[i].name);
        }
        
        printf("\n---------------------------------------------------------\n");
    }

    printf("Adventure Completed! Safely returning to the starting point.\n");
}

int main() {
    intergalactic_adventure();
    return 0;
}