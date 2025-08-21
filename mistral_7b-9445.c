//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define SURVIVOR_NAME_LENGTH 20
#define MAX_STOCK 100
#define FOOD_PER_DAY 5
#define WATER_PER_DAY 10

typedef struct {
    char name[SURVIVOR_NAME_LENGTH];
    int food;
    int water;
} Survivor;

void print_survivor_status(Survivor survivor) {
    printf("%s: Food %d, Water %d\n", survivor.name, survivor.food, survivor.water);
}

int main() {
    srand(time(NULL));

    Survivor survivor = {"Max", 50, 50};

    while (survivor.food > 0 && survivor.water > 0) {
        survivor.food -= FOOD_PER_DAY;
        survivor.water -= WATER_PER_DAY;

        int random_event = rand() % 3;

        switch (random_event) {
            case 0:
                survivor.food += rand() % 20;
                printf("You found some food!\n");
                break;
            case 1:
                survivor.water += rand() % 20;
                printf("You found some water!\n");
                break;
            case 2:
                survivor.food -= rand() % 10;
                survivor.water -= rand() % 10;
                printf("You encountered a bandit! Lost some food and water.\n");
                break;
            default:
                printf("Invalid event!\n");
                break;
        }

        print_survivor_status(survivor);
    }

    printf("You died.\n");

    return 0;
}