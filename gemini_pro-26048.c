//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HUNGER 100
#define MAX_THIRST 100
#define MAX_RADIATION 100

typedef struct {
    int hunger;
    int thirst;
    int radiation;
    int distance;
} survivor;

survivor create_survivor() {
    survivor s;
    s.hunger = MAX_HUNGER;
    s.thirst = MAX_THIRST;
    s.radiation = 0;
    s.distance = 0;
    return s;
}

void update_survivor(survivor *s, int hunger, int thirst, int radiation, int distance) {
    s->hunger -= hunger;
    s->thirst -= thirst;
    s->radiation += radiation;
    s->distance += distance;
}

void print_survivor(survivor s) {
    printf("Hunger: %d\n", s.hunger);
    printf("Thirst: %d\n", s.thirst);
    printf("Radiation: %d\n", s.radiation);
    printf("Distance: %d\n", s.distance);
}

int main() {
    srand(time(NULL));

    survivor s = create_survivor();

    while (s.hunger > 0 && s.thirst > 0 && s.radiation < MAX_RADIATION) {
        int hunger = rand() % 10;
        int thirst = rand() % 10;
        int radiation = rand() % 10;
        int distance = rand() % 10;

        update_survivor(&s, hunger, thirst, radiation, distance);

        printf("Day %d\n", s.distance);
        print_survivor(s);
    }

    if (s.hunger <= 0) {
        printf("You died of starvation.\n");
    } else if (s.thirst <= 0) {
        printf("You died of dehydration.\n");
    } else if (s.radiation >= MAX_RADIATION) {
        printf("You died of radiation poisoning.\n");
    }

    return 0;
}