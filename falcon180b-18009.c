//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 1000
#define NUM_CITIES 100
#define NUM_DEFENSES 10
#define NUM_YEARS 50

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point location;
    int defense;
} City;

City cities[NUM_CITIES];
int alienInvasionProbability[NUM_YEARS];

void generateCities() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].location.x = rand() % 1000;
        cities[i].location.y = rand() % 1000;
        cities[i].defense = rand() % 10;
    }
}

void generateAlienInvasionProbability() {
    for (int i = 0; i < NUM_YEARS; i++) {
        int totalDefense = 0;
        for (int j = 0; j < NUM_CITIES; j++) {
            totalDefense += cities[j].defense;
        }
        alienInvasionProbability[i] = (100 - totalDefense) / 10;
    }
}

void printAlienInvasionProbability() {
    printf("Alien Invasion Probability:\n");
    for (int i = 0; i < NUM_YEARS; i++) {
        printf("%d: %d%%\n", i + 1, alienInvasionProbability[i]);
    }
}

int main() {
    generateCities();
    generateAlienInvasionProbability();
    printAlienInvasionProbability();
    return 0;
}