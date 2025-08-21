//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPACESHIPS 5
#define MAX_PLANETS 10
#define MAX_ENEMIES 3

typedef struct {
    char name[30];
    int hullIntegrity;
    int weaponsPower;
    int stealthLevel;
} Spaceship;

typedef struct {
    char name[30];
    int distance;
    int enemyPresence;
} Planet;

Spaceship createSpaceship(char name[], int hull, int weapons, int stealth) {
    Spaceship ship;
    strcpy(ship.name, name);
    ship.hullIntegrity = hull;
    ship.weaponsPower = weapons;
    ship.stealthLevel = stealth;
    return ship;
}

Planet createPlanet(char name[], int distance, int enemies) {
    Planet planet;
    strcpy(planet.name, name);
    planet.distance = distance;
    planet.enemyPresence = enemies;
    return planet;
}

void displayStatus(Spaceship ship) {
    printf("Spaceship: %s\n", ship.name);
    printf("Hull Integrity: %d\n", ship.hullIntegrity);
    printf("Weapons Power: %d\n", ship.weaponsPower);
    printf("Stealth Level: %d\n", ship.stealthLevel);
}

void encounter(Planet planet, Spaceship *ship) {
    printf("You've approached Planet: %s.\n", planet.name);
    if (planet.enemyPresence > 0) {
        printf("Warning! Enemies detected! Prepare to battle!\n");
        while (planet.enemyPresence > 0 && ship->hullIntegrity > 0) {
            printf("Select an action:\n1. Attack\n2. Flee\n");
            int choice;
            scanf("%d", &choice);
            if (choice == 1) {
                printf("Attacking...\n");
                planet.enemyPresence--;
                printf("Enemy defeated! Enemies left: %d\n", planet.enemyPresence);
            } else if (choice == 2) {
                printf("Fleeing!\n");
                if (rand() % 2) {
                    printf("Success! You escaped.\n");
                    break;
                } else {
                    printf("Failed to escape! Enemies attacking!\n");
                    ship->hullIntegrity -= 20;
                }
            } else {
                printf("Invalid choice!\n");
            }
        }
        if (ship->hullIntegrity <= 0) {
            printf("Your ship was destroyed. Game Over.\n");
            exit(0);
        }
    } else {
        printf("Planet is safe to explore. Proceed with caution.\n");
    }
}

void exploreSpace(Spaceship ship) {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i + 1);
        planets[i].distance = rand() % 100;
        planets[i].enemyPresence = rand() % (MAX_ENEMIES + 1);
    }

    printf("Exploring Space...\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Approaching %s at distance %d...\n", planets[i].name, planets[i].distance);
        encounter(planets[i], &ship);
        displayStatus(ship);
    }
}

int main() {
    Spaceship playerShip = createSpaceship("The Paranoid Explorer", 100, 50, 70);
    displayStatus(playerShip);
    exploreSpace(playerShip);
    
    return 0;
}