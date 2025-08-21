//MISTRAL-7B DATASET v1.0 Category: Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SURVIVORS_COUNT 10
#define MAX_RESOURCES 100
#define WATER_NEED 10
#define FOOD_NEED 20

typedef struct {
    int id;
    int thirst;
    int hunger;
    int resources;
} Survivor;

void initSurvivors(Survivor survivors[]) {
    for (int i = 0; i < SURVIVORS_COUNT; i++) {
        survivors[i].id = i + 1;
        survivors[i].thirst = 0;
        survivors[i].hunger = 0;
        survivors[i].resources = 0;
    }
}

void printSurvivorStatus(Survivor survivor) {
    printf("Survivor %d: Thirst: %d, Hunger: %d, Resources: %d\n", survivor.id, survivor.thirst, survivor.hunger, survivor.resources);
}

void updateSurvivorNeeds(Survivor* survivor) {
    survivor->thirst += 1;
    survivor->hunger += 1;
}

void collectResources(Survivor* survivor, int resourcesCollected) {
    survivor->resources += resourcesCollected;
}

void drinkWater(Survivor* survivor, int amount) {
    survivor->thirst -= amount;
    survivor->resources -= 5;
}

void eatFood(Survivor* survivor, int amount) {
    survivor->hunger -= amount;
    survivor->resources -= 10;
}

void simulateDay(Survivor survivors[]) {
    for (int i = 0; i < SURVIVORS_COUNT; i++) {
        updateSurvivorNeeds(&survivors[i]);
        if (survivors[i].thirst > WATER_NEED) {
            drinkWater(&survivors[i], WATER_NEED);
        }
        if (survivors[i].hunger > FOOD_NEED) {
            eatFood(&survivors[i], FOOD_NEED);
        }
        collectResources(&survivors[i], rand() % (MAX_RESOURCES / SURVIVORS_COUNT) + 1);
    }
}

int main() {
    srand(time(NULL));
    Survivor survivors[SURVIVORS_COUNT];
    initSurvivors(survivors);
    for (int day = 0; day < 30; day++) {
        printf("Day %d:\n", day + 1);
        for (int i = 0; i < SURVIVORS_COUNT; i++) {
            printSurvivorStatus(survivors[i]);
        }
        simulateDay(survivors);
        printf("\n");
    }
    return 0;
}