//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10
#define MAX_PLANETS 20
#define MAX_ITEMS 30

typedef struct {
    char name[20];
    int health;
    int attack;
} enemy_t;

typedef struct {
    char name[20];
    int health;
} planet_t;

typedef struct {
    char name[20];
    int value;
} item_t;

enemy_t enemies[MAX_ENEMIES];
planet_t planets[MAX_PLANETS];
item_t items[MAX_ITEMS];

void generate_enemies() {
    int i;
    for (i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].health = rand() % 100 + 1;
        enemies[i].attack = rand() % 100 + 1;
        sprintf(enemies[i].name, "Enemy %d", i+1);
    }
}

void generate_planets() {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        planets[i].health = rand() % 100 + 1;
        sprintf(planets[i].name, "Planet %d", i+1);
    }
}

void generate_items() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].value = rand() % 100 + 1;
        sprintf(items[i].name, "Item %d", i+1);
    }
}

void print_enemies() {
    int i;
    printf("Enemies:\n");
    for (i = 0; i < MAX_ENEMIES; i++) {
        printf("%s - Health: %d - Attack: %d\n", enemies[i].name, enemies[i].health, enemies[i].attack);
    }
}

void print_planets() {
    int i;
    printf("Planets:\n");
    for (i = 0; i < MAX_PLANETS; i++) {
        printf("%s - Health: %d\n", planets[i].name, planets[i].health);
    }
}

void print_items() {
    int i;
    printf("Items:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        printf("%s - Value: %d\n", items[i].name, items[i].value);
    }
}

int main() {
    srand(time(NULL));

    generate_enemies();
    generate_planets();
    generate_items();

    print_enemies();
    print_planets();
    print_items();

    return 0;
}