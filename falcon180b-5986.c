//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ENEMIES 5
#define MAX_ITEMS 5

typedef struct {
    int x, y;
} Vector2D;

typedef struct {
    char name[20];
    int health;
    Vector2D position;
} Planet;

typedef struct {
    char name[20];
    int attack;
    Vector2D position;
} Enemy;

typedef struct {
    char name[20];
    int value;
    Vector2D position;
} Item;

void generatePlanets(Planet planets[], int numPlanets) {
    srand(time(NULL));

    for (int i = 0; i < numPlanets; i++) {
        planets[i].health = rand() % 100 + 1;
        planets[i].position.x = rand() % 100;
        planets[i].position.y = rand() % 100;

        printf("Generated planet: %s at (%d, %d)\n", planets[i].name, planets[i].position.x, planets[i].position.y);
    }
}

void generateEnemies(Enemy enemies[], int numEnemies) {
    srand(time(NULL));

    for (int i = 0; i < numEnemies; i++) {
        enemies[i].attack = rand() % 50 + 1;
        enemies[i].position.x = rand() % 100;
        enemies[i].position.y = rand() % 100;

        printf("Generated enemy: %s at (%d, %d)\n", enemies[i].name, enemies[i].position.x, enemies[i].position.y);
    }
}

void generateItems(Item items[], int numItems) {
    srand(time(NULL));

    for (int i = 0; i < numItems; i++) {
        items[i].value = rand() % 100 + 1;
        items[i].position.x = rand() % 100;
        items[i].position.y = rand() % 100;

        printf("Generated item: %s at (%d, %d)\n", items[i].name, items[i].position.x, items[i].position.y);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Enemy enemies[MAX_ENEMIES];
    Item items[MAX_ITEMS];

    generatePlanets(planets, MAX_PLANETS);
    generateEnemies(enemies, MAX_ENEMIES);
    generateItems(items, MAX_ITEMS);

    return 0;
}