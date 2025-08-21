//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 3
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int fuel;
    int attackPower;
} Spaceship;

typedef struct {
    char name[NAME_LENGTH];
    int resources;
    int dangerLevel;
} Planet;

void initialize_spaceships(Spaceship ships[], int count);
void initialize_planets(Planet planets[], int count);
void display_spaceships(Spaceship ships[], int count);
void display_planets(Planet planets[], int count);
void engage_in_combat(Spaceship *attacker, Spaceship *defender);
void explore_planet(Spaceship *ship, Planet *planet);
void refuel_spaceship(Spaceship *ship, int amount);
void game_loop(Spaceship ships[], Planet planets[], int numShips, int numPlanets);

int main() {
    srand(time(NULL));
    Spaceship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];
    
    initialize_spaceships(ships, MAX_SHIPS);
    initialize_planets(planets, MAX_PLANETS);
    
    game_loop(ships, planets, MAX_SHIPS, MAX_PLANETS);
    
    return 0;
}

void initialize_spaceships(Spaceship ships[], int count) {
    const char *names[] = {"Apollo", "Odyssey", "Voyager", "Discovery", "Endeavour"};
    for (int i = 0; i < count; i++) {
        strcpy(ships[i].name, names[i]);
        ships[i].health = 100 + rand() % 101; // 100 to 200 health
        ships[i].fuel = 50 + rand() % 51; // 50 to 100 fuel
        ships[i].attackPower = 10 + rand() % 41; // 10 to 50 attack power
    }
}

void initialize_planets(Planet planets[], int count) {
    const char *names[] = {"Zeta Prime", "Alpha Centauri", "Gamma Delta"};
    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].resources = 100 + rand() % 201; // 100 to 300 resources
        planets[i].dangerLevel = rand() % 101; // 0 to 100 danger level
    }
}

void display_spaceships(Spaceship ships[], int count) {
    printf("\nSpaceships:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Health: %d | Fuel: %d | Attack Power: %d\n", 
            ships[i].name, ships[i].health, ships[i].fuel, ships[i].attackPower);
    }
}

void display_planets(Planet planets[], int count) {
    printf("\nPlanets:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Resources: %d | Danger Level: %d\n", 
            planets[i].name, planets[i].resources, planets[i].dangerLevel);
    }
}

void engage_in_combat(Spaceship *attacker, Spaceship *defender) {
    printf("%s engages in combat with %s!\n", attacker->name, defender->name);
    defender->health -= attacker->attackPower;
    if (defender->health <= 0) {
        printf("%s has been destroyed!\n", defender->name);
    } else {
        printf("%s retaliates!\n", defender->name);
        attacker->health -= defender->attackPower;
        if (attacker->health <= 0) {
            printf("%s has been destroyed!\n", attacker->name);
        }
    }
}

void explore_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel <= 0) {
        printf("%s has run out of fuel and cannot explore!\n", ship->name);
        return;
    }
    
    printf("%s is exploring %s...\n", ship->name, planet->name);
    ship->fuel -= 10; // Cost of exploring
    printf("Exploration Successful! Resources found: %d\n", planet->resources);
    planet->resources -= rand() % 50; // Consume some resources
}

void refuel_spaceship(Spaceship *ship, int amount) {
    ship->fuel += amount;
    printf("%s refueled! Current fuel: %d\n", ship->name, ship->fuel);
}

void game_loop(Spaceship ships[], Planet planets[], int numShips, int numPlanets) {
    int choice, currentShipIndex = 0;
    
    while(1) {
        display_spaceships(ships, numShips);
        display_planets(planets, numPlanets);
        
        printf("\nSelect an action: \n1. Explore Planet \n2. Engage Combat \n3. Refuel \n4. Exit\n");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Select a spaceship (0 to %d): ", numShips - 1);
                scanf("%d", &currentShipIndex);
                int planetIndex;
                printf("Select a planet (0 to %d): ", numPlanets - 1);
                scanf("%d", &planetIndex);
                explore_planet(&ships[currentShipIndex], &planets[planetIndex]);
                break;
            case 2:
                printf("Select an attacking spaceship (0 to %d): ", numShips - 1);
                scanf("%d", &currentShipIndex);
                int targetIndex;
                printf("Select a target spaceship (0 to %d): ", numShips - 1);
                scanf("%d", &targetIndex);
                engage_in_combat(&ships[currentShipIndex], &ships[targetIndex]);
                break;
            case 3:
                printf("Select a spaceship to refuel (0 to %d): ", numShips - 1);
                scanf("%d", &currentShipIndex);
                refuel_spaceship(&ships[currentShipIndex], 30); // Refuel by 30
                break;
            case 4:
                printf("Exiting game. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}