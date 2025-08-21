//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 5
#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
    int defense;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
    int resources;
    Planet homePlanet;
} Spaceship;

void initializeEnemy(Enemy *enemy, const char *name, int health, int attack) {
    snprintf(enemy->name, MAX_NAME_LENGTH, "%s", name);
    enemy->health = health;
    enemy->attack = attack;
}

void initializePlanet(Planet *planet, const char *name, int resources, int defense) {
    snprintf(planet->name, MAX_NAME_LENGTH, "%s", name);
    planet->resources = resources;
    planet->defense = defense;
}

void initializeSpaceship(Spaceship *ship, const char *name, int health, int attack, Planet homePlanet) {
    snprintf(ship->name, MAX_NAME_LENGTH, "%s", name);
    ship->health = health;
    ship->attack = attack;
    ship->resources = 0;
    ship->homePlanet = homePlanet;
}

void displayStatus(Spaceship *ship) {
    printf("Spaceship: %s\n", ship->name);
    printf("Health: %d\n", ship->health);
    printf("Attack: %d\n", ship->attack);
    printf("Resources: %d\n", ship->resources);
    printf("Home Planet: %s\n", ship->homePlanet.name);
}

void attackEnemy(Spaceship *ship, Enemy *enemy) {
    printf("%s attacks %s!\n", ship->name, enemy->name);
    enemy->health -= ship->attack;

    if (enemy->health <= 0) {
        printf("%s has defeated %s!\n", ship->name, enemy->name);
    } else {
        printf("%s counterattacks!\n", enemy->name);
        ship->health -= enemy->attack;

        if (ship->health <= 0) {
            printf("%s has been defeated!\n", ship->name);
        }
    }
}

int main() {
    srand(time(NULL));

    Spaceship spaceship;
    Planet homePlanet;
    initializePlanet(&homePlanet, "Earth", 100, 50);
    initializeSpaceship(&spaceship, "StarChaser", 100, 20, homePlanet);

    Enemy enemies[MAX_ENEMIES];
    initializeEnemy(&enemies[0], "Zorgon", 50, 10);
    initializeEnemy(&enemies[1], "Gorgon", 60, 12);
    initializeEnemy(&enemies[2], "Morgon", 70, 14);
    initializeEnemy(&enemies[3], "Horgon", 80, 15);
    initializeEnemy(&enemies[4], "Torgon", 90, 18);

    displayStatus(&spaceship);
    printf("\nEnemies encountered:\n");

    for (int i = 0; i < MAX_ENEMIES; i++) {
        printf("%s (Health: %d, Attack: %d)\n", enemies[i].name, enemies[i].health, enemies[i].attack);
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (spaceship.health > 0) {
            printf("\nA battle commences against %s!\n", enemies[i].name);
            attackEnemy(&spaceship, &enemies[i]);
            printf("Current spaceship health: %d\n", spaceship.health);
        } else {
            printf("Game Over! Your spaceship has been destroyed.\n");
            break;
        }
    }

    if (spaceship.health > 0) {
        printf("\nAll enemies have been defeated! Resources collected: %d\n", spaceship.resources);
    }

    return 0;
}