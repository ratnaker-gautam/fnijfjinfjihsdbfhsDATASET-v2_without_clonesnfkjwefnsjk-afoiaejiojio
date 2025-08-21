//Falcon-180B DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SURVIVORS 10
#define NUM_DAYS 30
#define FOOD_PER_DAY 3
#define WATER_PER_DAY 2

typedef struct {
    char name[20];
    int health;
    int food;
    int water;
} Survivor;

void generateSurvivors(Survivor *survivors) {
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        sprintf(survivors[i].name, "Survivor %d", i + 1);
        survivors[i].health = rand() % 100;
        survivors[i].food = FOOD_PER_DAY * NUM_DAYS;
        survivors[i].water = WATER_PER_DAY * NUM_DAYS;
    }
}

void printSurvivors(Survivor *survivors) {
    printf("Survivors:\n");
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        printf("%s: Health %d, Food %d, Water %d\n", survivors[i].name, survivors[i].health, survivors[i].food, survivors[i].water);
    }
}

void dayPasses(Survivor *survivors) {
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        survivors[i].food -= FOOD_PER_DAY;
        survivors[i].water -= WATER_PER_DAY;

        if (survivors[i].food <= 0) {
            printf("%s starves to death.\n", survivors[i].name);
            exit(0);
        }

        if (survivors[i].water <= 0) {
            printf("%s dies of thirst.\n", survivors[i].name);
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    Survivor survivors[NUM_SURVIVORS];
    generateSurvivors(survivors);
    printSurvivors(survivors);

    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("Day %d:\n", day);
        dayPasses(survivors);
        if (day % 5 == 0) {
            printf("A sandstorm hits, reducing everyone's health by 10.\n");
            for (int i = 0; i < NUM_SURVIVORS; i++) {
                survivors[i].health -= 10;
            }
        }
        printSurvivors(survivors);
    }

    return 0;
}