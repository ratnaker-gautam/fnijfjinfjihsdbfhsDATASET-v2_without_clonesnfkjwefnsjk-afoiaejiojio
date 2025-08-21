//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIENS 50
#define MAX_ITEMS 20

typedef struct {
    char name[20];
    int health;
    int attack;
} Alien;

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    char name[20];
    int population;
} Planet;

void generatePlanets() {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        Planet planets[MAX_PLANETS] = {{"Earth", 1000}, {"Mars", 500}, {"Jupiter", 200}, {"Saturn", 300}, {"Uranus", 400}, {"Neptune", 800}, {"Mercury", 50}, {"Venus", 75}, {"Pluto", 25}, {"Moon", 0}};
        printf("Planet %d: %s with a population of %d\n", i+1, planets[i].name, planets[i].population);
    }
}

void generateAliens() {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        Alien aliens[MAX_ALIENS] = {{"Zorgon", 100, 50}, {"Flargh", 75, 40}, {"Gronk", 50, 30}, {"Snarfblatt", 25, 20}, {"Blarg", 150, 80}, {"Snoo", 60, 25}, {"Floob", 45, 15}, {"Plooble", 30, 10}, {"Snivvle", 20, 5}, {"Gleep", 10, 1}};
        printf("Alien %d: %s with %d health and %d attack\n", i+1, aliens[i].name, aliens[i].health, aliens[i].attack);
    }
}

void generateItems() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        Item items[MAX_ITEMS] = {{"Laser Gun", 50}, {"Shield", 30}, {"Health Pack", 20}, {"Teleporter", 75}, {"Bomb", 40}, {"Hologram", 25}, {"Cloaking Device", 60}, {"EMP", 45}, {"Plasma Cannon", 35}, {"Grappling Hook", 15}};
        printf("Item %d: %s worth %d credits\n", i+1, items[i].name, items[i].value);
    }
}

int main() {
    srand(time(NULL));
    generatePlanets();
    generateAliens();
    generateItems();
    return 0;
}