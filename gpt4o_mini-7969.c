//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3

typedef struct {
    char name[30];
    float distance; // in light years
    float resources; // resources abundance
} Planet;

typedef struct {
    char name[30];
    float speed; // in light years per hour
    float fuel; // in liters
} Spaceship;

typedef struct {
    Spaceship ships[MAX_SHIPS];
    int ship_count;
} Fleet;

void initialize_planets(Planet planets[]) {
    const char *names[MAX_PLANETS] = {"Zygor", "Lumera", "Thalax", "Kartar", "Nebulus"};
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].distance = (rand() % 1000) + 1;  // Distance between 1 and 1000 light years
        planets[i].resources = (rand() % 100) + 1;  // Resources between 1 and 100 units
    }
}

void initialize_fleet(Fleet *fleet) {
    const char *names[MAX_SHIPS] = {"Starblazer", "Galactic Voyager", "Cosmic Explorer"};
    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(fleet->ships[i].name, names[i]);
        fleet->ships[i].speed = (rand() % 10) + 1;  // Speed between 1 and 10 light years per hour
        fleet->ships[i].fuel = (rand() % 1000) + 100;  // Fuel between 100 and 1000 liters
    }
    fleet->ship_count = MAX_SHIPS;
}

void display_planets(Planet planets[]) {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s - Distance: %.2f light years, Resources: %.2f\n",
                i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void display_fleet(Fleet *fleet) {
    printf("\nAvailable Spaceships:\n");
    for (int i = 0; i < fleet->ship_count; i++) {
        printf("%d. %s - Speed: %.2f light years/hour, Fuel: %.2f liters\n",
                i + 1, fleet->ships[i].name, fleet->ships[i].speed, fleet->ships[i].fuel);
    }
}

void travel_to_planet(Fleet *fleet, Planet planets[], int ship_index, int planet_index) {
    if (ship_index < 0 || ship_index >= fleet->ship_count || planet_index < 0 || planet_index >= MAX_PLANETS) {
        printf("Invalid ship or planet selection.\n");
        return;
    }

    float distance = planets[planet_index].distance;
    float ship_speed = fleet->ships[ship_index].speed;
    float travel_time = distance / ship_speed; // in hours

    if (fleet->ships[ship_index].fuel <= 0) {
        printf("Not enough fuel to travel!\n");
        return;
    }

    printf("Traveling to %s with %s...\n", planets[planet_index].name, fleet->ships[ship_index].name);
    printf("Estimated travel time: %.2f hours\n", travel_time);

    fleet->ships[ship_index].fuel -= travel_time * 10; // Assuming fuel consumption rate
    if (fleet->ships[ship_index].fuel < 0) {
        fleet->ships[ship_index].fuel = 0;
        printf("The ship has run out of fuel during the trip!\n");
    } else {
        printf("Arrived at %s. Remaining fuel: %.2f liters\n", planets[planet_index].name, fleet->ships[ship_index].fuel);
        printf("Resources found: %.2f units\n", planets[planet_index].resources);
    }
}

int main() {
    srand(time(NULL));
    
    Planet planets[MAX_PLANETS];
    initialize_planets(planets);

    Fleet fleet;
    initialize_fleet(&fleet);

    while (1) {
        display_planets(planets);
        display_fleet(&fleet);

        int ship_choice, planet_choice;
        printf("\nChoose a spaceship (1-%d) or 0 to exit: ", MAX_SHIPS);
        scanf("%d", &ship_choice);
        if (ship_choice == 0) break;
        
        printf("Choose a planet (1-%d): ", MAX_PLANETS);
        scanf("%d", &planet_choice);

        travel_to_planet(&fleet, planets, ship_choice - 1, planet_choice - 1);
    }

    printf("Thank you for playing the Space Adventure!\n");
    return 0;
}