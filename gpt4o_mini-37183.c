//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_CARGO 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance; // distance from Earth in light-years
    float resources; // resources available on the planet
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float cargo[MAX_CARGO];
    float currentLocation; // Distance from Earth
} Spaceship;

void initializePlanets(Planet planets[], int numPlanets) {
    const char *planetNames[] = {
        "Zyphora", "Krypton", "Lunaris", "Xenthar", "Draxon",
        "Nebulon", "Cygnus", "Andromeda", "Orionis", "Vulcan"
    };

    for (int i = 0; i < numPlanets; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].distance = (rand() % 100 + 1) / 10.0; // Random distance from 0.1 to 10 light-years
        planets[i].resources = (rand() % 100 + 1); // Random resources from 1 to 100
    }
}

void printPlanets(Planet planets[], int numPlanets) {
    printf("Available Planets:\n");
    for (int i = 0; i < numPlanets; i++) {
        printf(" %d. %s - Distance: %.1f light-years, Resources: %.1f\n", 
            i + 1, planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void initializeSpaceship(Spaceship *ship, const char* name) {
    strcpy(ship->name, name);
    ship->currentLocation = 0;
    for (int i = 0; i < MAX_CARGO; i++) {
        ship->cargo[i] = 0;
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    ship->currentLocation += planet->distance;
    printf("%s has traveled to %s (Distance: %.1f light-years)\n", ship->name, planet->name, planet->distance);
}

void collectResources(Spaceship *ship, Planet *planet) {
    for (int i = 0; i < MAX_CARGO; i++) {
        if (ship->cargo[i] == 0) { // Find an empty cargo slot
            ship->cargo[i] = planet->resources;
            planet->resources = 0; // Resources collected
            printf("%s collected %.1f resources from %s\n", ship->name, ship->cargo[i], planet->name);
            return;
        }
    }
    printf("Cargo hold full! Cannot collect more resources.\n");
}

void checkCargo(Spaceship *ship) {
    printf("%s's Cargo Status:\n", ship->name);
    for (int i = 0; i < MAX_CARGO; i++) {
        if (ship->cargo[i] > 0) {
            printf(" Cargo Slot %d: %.1f resources\n", i + 1, ship->cargo[i]);
        } else {
            printf(" Cargo Slot %d: Empty\n", i + 1);
        }
    }
}

int main() {
    srand(time(0));
    
    Planet planets[MAX_PLANETS];
    initializePlanets(planets, MAX_PLANETS);
    
    printPlanets(planets, MAX_PLANETS);
    
    Spaceship spaceship;
    char spaceshipName[MAX_NAME_LENGTH];
    
    printf("Enter your spaceship name: ");
    fgets(spaceshipName, sizeof(spaceshipName), stdin);
    spaceshipName[strcspn(spaceshipName, "\n")] = 0; // Remove newline character

    initializeSpaceship(&spaceship, spaceshipName);

    int choice = 0;
    while (choice != -1) {
        printf("Choose a planet to travel (1-%d) or enter -1 to exit: ", MAX_PLANETS);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_PLANETS) {
            travelToPlanet(&spaceship, &planets[choice - 1]);
            collectResources(&spaceship, &planets[choice - 1]);
       } else if (choice == -1) {
            break;
       } else {
            printf("Invalid choice! Please try again.\n");
       }
       checkCargo(&spaceship);
    }

    printf("Ending mission, %s!\n", spaceship.name);
    return 0;
}