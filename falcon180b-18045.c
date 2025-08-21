//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 10
#define EARTH_RADIUS 6371
#define MAX_ENEMY_SHIPS 10

typedef struct {
    char name[WORD_LENGTH];
    int health;
    int attack;
    int defense;
    int speed;
} SpaceShip;

typedef struct {
    int x;
    int y;
    int z;
} Vector3D;

void generateRandomSpaceShip(SpaceShip* ship) {
    strcpy(ship->name, "Unnamed");
    ship->health = rand() % 100 + 1;
    ship->attack = rand() % 100 + 1;
    ship->defense = rand() % 100 + 1;
    ship->speed = rand() % 100 + 1;
}

void printSpaceShipStats(SpaceShip* ship) {
    printf("Name: %s\n", ship->name);
    printf("Health: %d\n", ship->health);
    printf("Attack: %d\n", ship->attack);
    printf("Defense: %d\n", ship->defense);
    printf("Speed: %d\n\n", ship->speed);
}

int main() {
    srand(time(NULL));

    SpaceShip playerShip;
    generateRandomSpaceShip(&playerShip);
    printf("You are now the captain of the %s!\n", playerShip.name);
    printSpaceShipStats(&playerShip);

    SpaceShip enemyShips[MAX_ENEMY_SHIPS];
    int numEnemyShips = 0;

    while(numEnemyShips < MAX_ENEMY_SHIPS) {
        SpaceShip newEnemyShip;
        generateRandomSpaceShip(&newEnemyShip);
        if(strcmp(newEnemyShip.name, playerShip.name)!= 0) {
            enemyShips[numEnemyShips] = newEnemyShip;
            numEnemyShips++;
        }
    }

    for(int i = 0; i < numEnemyShips; i++) {
        printf("Enemy ship %d spotted!\n", i+1);
        printSpaceShipStats(&enemyShips[i]);
    }

    return 0;
}