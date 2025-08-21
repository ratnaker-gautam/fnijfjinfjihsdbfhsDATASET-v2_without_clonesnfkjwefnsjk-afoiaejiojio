//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CREW 10
#define MAX_PLANETS 5

// Enumeration for the different ship statuses
typedef enum {
    DOCKED,
    EXPLORING,
    COMBAT,
    REPAIRING
} ShipStatus;

// Structure to define a crew member
typedef struct {
    char name[50];
    char role[50];
    int health;
} CrewMember;

// Structure to define a planet
typedef struct {
    char name[50];
    int resources;
    int dangerLevel;
} Planet;

// Structure to define a spaceship
typedef struct {
    char name[50];
    ShipStatus status;
    CrewMember crew[MAX_CREW];
    int crewCount;
    int fuel;
} Spaceship;

// Function prototypes
void initializeSpaceship(Spaceship* ship, const char* name);
void addCrewMember(Spaceship* ship, const char* name, const char* role);
void displayCrew(Spaceship* ship);
void travelToPlanet(Spaceship* ship, Planet* planet);
void explorePlanet(Planet* planet);
void combat(Planet* planet);
void repairShip(Spaceship* ship);
void displayStatus(Spaceship* ship);

int main() {
    srand(time(NULL));
    
    Spaceship myShip;
    initializeSpaceship(&myShip, "SS Adventure");

    addCrewMember(&myShip, "Ada", "Captain");
    addCrewMember(&myShip, "Babbage", "Engineer");
    addCrewMember(&myShip, "Turing", "Navigator");
    displayCrew(&myShip);

    Planet planets[MAX_PLANETS] = {
        {"Aetheria", 100, 1},
        {"Nebulon", 200, 2},
        {"Quasarion", 300, 3},
        {"Stellarium", 150, 1},
        {"Galaxia", 250, 4}
    };

    for (int i = 0; i < MAX_PLANETS; i++) {
        travelToPlanet(&myShip, &planets[i]);
    }

    displayStatus(&myShip);

    return 0;
}

// Initialize the spaceship
void initializeSpaceship(Spaceship* ship, const char* name) {
    strcpy(ship->name, name);
    ship->status = DOCKED;
    ship->crewCount = 0;
    ship->fuel = 100; // Full tank
    printf("Spaceship %s initialized and ready for adventure!\n", ship->name);
}

// Add a crew member to the spaceship
void addCrewMember(Spaceship* ship, const char* name, const char* role) {
    if (ship->crewCount < MAX_CREW) {
        strcpy(ship->crew[ship->crewCount].name, name);
        strcpy(ship->crew[ship->crewCount].role, role);
        ship->crew[ship->crewCount].health = 100; // Full health
        ship->crewCount++;
        printf("Crew member %s added as %s.\n", name, role);
    } else {
        printf("Crew is at maximum capacity!\n");
    }
}

// Display the crew members on the spaceship
void displayCrew(Spaceship* ship) {
    printf("Crew of %s:\n", ship->name);
    for (int i = 0; i < ship->crewCount; i++) {
        printf("- %s (%s) - Health: %d\n", ship->crew[i].name, ship->crew[i].role, ship->crew[i].health);
    }
}

// Travel to a specified planet
void travelToPlanet(Spaceship* ship, Planet* planet) {
    if (ship->fuel <= 0) {
        printf("Not enough fuel to travel!\n");
        return;
    }
    
    ship->status = EXPLORING;
    printf("%s is traveling to %s...\n", ship->name, planet->name);
    ship->fuel -= 20; // Cost of travel
    explorePlanet(planet);
}

// Explore the planet
void explorePlanet(Planet* planet) {
    printf("Exploring planet %s. Resources found: %d. Danger level: %d.\n",
           planet->name, planet->resources, planet->dangerLevel);
    
    // Combat mechanics simulated
    if (planet->dangerLevel > 2) {
        combat(planet);
    } else {
        printf("Safe exploration on %s!\n", planet->name);
    }
}

// Simulate combat on the planet
void combat(Planet* planet) {
    printf("Engaging in combat on %s! Danger level: %d.\n", planet->name, planet->dangerLevel);
    printf("Retreating...\n");
}

// Repair the spaceship after a journey
void repairShip(Spaceship* ship) {
    printf("Repairing ship %s...\n", ship->name);
    ship->fuel += 30; // Replenish fuel
    printf("Ship %s repaired and refueled!\n", ship->name);
}

// Display the status of the spaceship
void displayStatus(Spaceship* ship) {
    printf("Status of %s:\n", ship->name);
    printf("Current fuel: %d\n", ship->fuel);
    printf("Current status: ");
    
    switch(ship->status) {
        case DOCKED: printf("Docked\n"); break;
        case EXPLORING: printf("Exploring\n"); break;
        case COMBAT: printf("In Combat\n"); break;
        case REPAIRING: printf("Repairing\n"); break;
        default: printf("Unknown\n");
    }
}