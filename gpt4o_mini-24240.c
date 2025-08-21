//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20
#define MAX_DISTANCE 1000  // Light years
#define MAX_SPEED 100      // Light years per year

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance;  // Light years from Earth
    int exploration_difficulty; // 1 to 10 scale
} Planet;

void initialize_planet(Planet *planet, const char *name, int distance, int difficulty) {
    strncpy(planet->name, name, MAX_NAME_LENGTH);
    planet->distance = distance;
    planet->exploration_difficulty = difficulty;
}

void display_planet_info(const Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Distance: %d light years\n", planet->distance);
    printf("Exploration Difficulty: %d\n", planet->exploration_difficulty);
}

void explore_planet(const Planet *planet) {
    printf("Exploring planet %s...\n", planet->name);
    int success = rand() % 10 + 1; // Random success based on exploration difficulty
    if (success > planet->exploration_difficulty) {
        printf("Exploration of %s successful! Found valuable resources!\n", planet->name);
    } else {
        printf("Exploration of %s failed. Too many obstacles encountered.\n", planet->name);
    }
}

void travel_to_planet(const Planet *planet) {
    if (planet->distance <= MAX_DISTANCE) {
        printf("Traveling to %s...\n", planet->name);
        for (int year = 1; year <= (planet->distance / MAX_SPEED); year++) {
            printf("Year %d: %s - In transit...\n", year, planet->name);
            sleep(1);  // Simulate travel time
        }
        printf("Arrived at %s!\n", planet->name);
        explore_planet(planet);
    } else {
        printf("Error: %s is too far to travel to! Distance exceeds %d light years.\n", planet->name, MAX_DISTANCE);
    }
}

int main() {
    srand(time(0));  // Seed the random number generator
    Planet planets[MAX_PLANETS];

    // Initialize planets
    initialize_planet(&planets[0], "Zarconia", 800, 5);
    initialize_planet(&planets[1], "Floria", 600, 7);
    initialize_planet(&planets[2], "Cryon", 1200, 3); // Too far to travel
    initialize_planet(&planets[3], "Xarplon", 500, 8);
    initialize_planet(&planets[4], "Borealis", 450, 6);
    initialize_planet(&planets[5], "Lunaris", 300, 4);
    initialize_planet(&planets[6], "Meteoris", 400, 10);
    initialize_planet(&planets[7], "Terra Nova", 700, 5);
    initialize_planet(&planets[8], "Jovar", 300, 2);
    initialize_planet(&planets[9], "Qryptos", 950, 9);

    int choice;
    while (1) {
        printf("\nWelcome to the Space Adventure! Choose a planet to explore:\n");
        for (int i = 0; i < MAX_PLANETS; i++) {
            printf("%d. %s (Distance: %d light years, Difficulty: %d)\n",
                   i + 1, planets[i].name, planets[i].distance, planets[i].exploration_difficulty);
        }
        printf("%d. Exit\n", MAX_PLANETS + 1);
        
        printf("Enter your choice (1-%d): ", MAX_PLANETS + 1);
        scanf("%d", &choice);

        if (choice < 1 || choice > MAX_PLANETS + 1) {
            printf("Invalid choice! Please choose again.\n");
            continue;
        }
        if (choice == MAX_PLANETS + 1) {
            printf("Thank you for playing. Safe travels!\n");
            break;
        }

        travel_to_planet(&planets[choice - 1]);
    }

    return 0;
}