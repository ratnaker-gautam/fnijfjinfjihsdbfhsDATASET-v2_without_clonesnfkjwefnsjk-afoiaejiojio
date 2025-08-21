//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ENEMIES 3
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance;
    char description[100];
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int damage;
} Enemy;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int fuel;
    int gun_power;
} Spaceship;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Aethon");
    planets[0].distance = 320.5;
    strcpy(planets[0].description, "A desert planet with endless dunes.");

    strcpy(planets[1].name, "Zephyra");
    planets[1].distance = 150.2;
    strcpy(planets[1].description, "A lush world covered in dense forests.");

    strcpy(planets[2].name, "Glaron");
    planets[2].distance = 240.7;
    strcpy(planets[2].description, "A hostile planet with raging storms.");

    strcpy(planets[3].name, "Vesperon");
    planets[3].distance = 100.3;
    strcpy(planets[3].description, "Known for its stunning auroras and vast oceans.");

    strcpy(planets[4].name, "Vortexia");
    planets[4].distance = 410.1;
    strcpy(planets[4].description, "A mysterious planet surrounded by a black hole.");
}

void initialize_enemies(Enemy enemies[]) {
    strcpy(enemies[0].name, "Zylon");
    enemies[0].health = 100;
    enemies[0].damage = 20;

    strcpy(enemies[1].name, "Dracos");
    enemies[1].health = 120;
    enemies[1].damage = 25;

    strcpy(enemies[2].name, "Xerath");
    enemies[2].health = 80;
    enemies[2].damage = 15;
}

void print_planets(Planet planets[], int count) {
    printf("Planets in your galaxy:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s - Distance: %.2f light years\nDescription: %s\n\n", 
               i + 1, planets[i].name, planets[i].distance, planets[i].description);
    }
}

void encounter_enemy(Spaceship *ship, Enemy enemy) {
    printf("\nYou have encountered the enemy: %s!\n", enemy.name);
    while (ship->health > 0 && enemy.health > 0) {
        enemy.health -= ship->gun_power;
        printf("You attack! Enemy health: %d\n", enemy.health);
        
        if (enemy.health <= 0) {
            printf("You defeated %s!\n", enemy.name);
            break;
        }
        
        ship->health -= enemy.damage;
        printf("Enemy attacks! Your health: %d\n", ship->health);
        
        if (ship->health <= 0) {
            printf("You have been defeated by %s!\n", enemy.name);
            break;
        }
    }
}

void travel_to_planet(Spaceship *ship, Planet planet) {
    if (ship->fuel <= 0) {
        printf("Not enough fuel to travel to %s!\n", planet.name);
        return;
    }

    ship->fuel--;
    printf("Traveling to %s...\n", planet.name);
    printf("Arrived at %s!\n", planet.name);
}

int main() {
    srand(time(0));

    Planet planets[MAX_PLANETS];
    Enemy enemies[MAX_ENEMIES];
    Spaceship ship = {"Star Voyager", 200, 5, 25}; // name, health, fuel, gun_power

    initialize_planets(planets);
    initialize_enemies(enemies);
    
    print_planets(planets, MAX_PLANETS);

    int choice;
    while (1) {
        printf("Choose a planet to travel to (1-%d) or 0 to exit: ", MAX_PLANETS);
        scanf("%d", &choice);
        
        if (choice < 0 || choice > MAX_PLANETS) {
            printf("Invalid choice.\n");
            continue;
        }
        
        if (choice == 0) {
            printf("Exiting the adventure. Safe travels, space traveler!\n");
            break;
        }

        Planet selected_planet = planets[choice - 1];
        travel_to_planet(&ship, selected_planet);
        
        if (rand() % 2) { // Random enemy encounter
            Enemy enemy = enemies[rand() % MAX_ENEMIES];
            encounter_enemy(&ship, enemy);
        } else {
            printf("The journey was peaceful. Enjoy your time on %s!\n", selected_planet.name);
        }
        
        if (ship.health <= 0) {
            printf("Your ship has been destroyed. Game Over.\n");
            break;
        }
    }
    
    return 0;
}