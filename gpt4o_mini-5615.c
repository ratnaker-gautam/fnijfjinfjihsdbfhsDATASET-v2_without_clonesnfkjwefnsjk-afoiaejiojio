//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PLANETS 10
#define MAX_OPTIONS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
    int dangerLevel;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int fuel;
} Spaceship;

void initializePlanets(Planet planets[], int count);
void displayPlanets(Planet planets[], int count);
int choosePlanet(Planet planets[], int count);
void encounterOnPlanet(Planet planet, Spaceship *spaceship);
void travel(Spaceship *spaceship);
void status(Spaceship spaceship);

int main() {
    srand(time(0));

    Spaceship spaceship = {"Galaxy Explorer", 100, 100};
    Planet planets[MAX_PLANETS];
    initializePlanets(planets, MAX_PLANETS);

    int choice;

    while (1) {
        printf("\nWelcome to the Space Adventure Game!\n");
        travel(&spaceship);
        displayPlanets(planets, MAX_PLANETS);
        
        choice = choosePlanet(planets, MAX_PLANETS);
        if (choice == -1) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        encounterOnPlanet(planets[choice], &spaceship);
        status(spaceship);

        if (spaceship.health <= 0 || spaceship.fuel <= 0) {
            printf("Game Over! Your spaceship has failed its mission.\n");
            break;
        }
    }
    
    return 0;
}

void initializePlanets(Planet planets[], int count) {
    const char* planetNames[MAX_PLANETS] = {
        "Mars", "Venus", "Jupiter", "Saturn", "Mercury",
        "Neptune", "Earth", "Pluto", "Uranus", "Aldebaran"
    };

    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planetNames[i]);
        planets[i].resources = rand() % 100 + 1; // Random resources between 1 and 100
        planets[i].dangerLevel = rand() % 10; // Random danger level between 0 and 9
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Resources: %d, Danger Level: %d)\n",
               i, planets[i].name, planets[i].resources, planets[i].dangerLevel);
    }
}

int choosePlanet(Planet planets[], int count) {
    int choice;
    printf("Pick a planet by entering its number (or -1 to exit): ");
    scanf("%d", &choice);
    if (choice < -1 || choice >= count) {
        return -1; // Invalid choice
    }
    return choice;
}

void encounterOnPlanet(Planet planet, Spaceship *spaceship) {
    printf("\nYou have landed on %s!\n", planet.name);
    printf("Resources available: %d\n", planet.resources);
    
    int event = rand() % 3; // Random event
    if (event == 0) {
        printf("You mined resources successfully!\n");
        spaceship->fuel += planet.resources / 10; // Gain fuel based on mined resources
        if (spaceship->fuel > 100) spaceship->fuel = 100; // Cap fuel at 100
    } else if (event == 1) {
        printf("You encountered hostile aliens!\n");
        int damage = planet.dangerLevel * 10; // Damage based on danger level
        spaceship->health -= damage;
        printf("Your spaceship took %d damage!\n", damage);
    } else {
        printf("You found ancient alien technology!\n");
        spaceship->health += 20; // Gain health
        if (spaceship->health > 100) spaceship->health = 100; // Cap health at 100
    }
}

void travel(Spaceship *spaceship) {
    printf("\nTraveling...\n");
    if (spaceship->fuel > 0) {
        spaceship->fuel -= 10; // Spend fuel for traveling
        printf("Fuel remaining: %d\n", spaceship->fuel);
    } else {
        printf("Out of fuel! Unable to travel.\n");
        spaceship->health -= 10; // Take damage for being stranded
    }
}

void status(Spaceship spaceship) {
    printf("\nStatus of your spaceship:\n");
    printf("Name: %s\n", spaceship.name);
    printf("Health: %d\n", spaceship.health);
    printf("Fuel: %d\n", spaceship.fuel);
}