//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RESOURCES 100
#define MAX_HUMANS 10
#define MAX_DAYS 30

typedef struct {
    int food;
    int water;
    int medicine;
    int weapons;
    int days_survived;
} Survivor;

void initialize_survivor(Survivor *s) {
    s->food = rand() % MAX_RESOURCES + 1;
    s->water = rand() % MAX_RESOURCES + 1;
    s->medicine = rand() % MAX_RESOURCES + 1;
    s->weapons = rand() % MAX_RESOURCES + 1;
    s->days_survived = 0;
}

void print_resources(Survivor *s) {
    printf("Survivor resources:\n");
    printf("Food: %d\n", s->food);
    printf("Water: %d\n", s->water);
    printf("Medicine: %d\n", s->medicine);
    printf("Weapons: %d\n", s->weapons);
    printf("Days Survived: %d\n", s->days_survived);
    printf("----------------------------\n");
}

void forage(Survivor *s) {
    int found_food = rand() % 20;
    int found_water = rand() % 15;
    s->food += found_food;
    s->water += found_water;
    printf("Foraged: +%d Food, +%d Water\n", found_food, found_water);
}

void consume_resources(Survivor *s) {
    s->food -= rand() % 5 + 1;
    s->water -= rand() % 5 + 1;
    if (s->food < 0) s->food = 0;
    if (s->water < 0) s->water = 0;
}

void use_medicine(Survivor *s) {
    if (s->medicine > 0) {
        s->medicine--;
        printf("Used 1 medicine. Remaining medicine: %d\n", s->medicine);
    } else {
        printf("No medicine left to use.\n");
    }
}

void attack(Survivor *s) {
    if (s->weapons > 0) {
        s->weapons--;
        printf("Attacked a threat! Remaining weapons: %d\n", s->weapons);
    } else {
        printf("No weapons left to attack!\n");
    }
}

int main() {
    srand(time(NULL));
    
    Survivor survivor[MAX_HUMANS];
    for (int i = 0; i < MAX_HUMANS; i++) {
        printf("Initializing survivor %d...\n", i + 1);
        initialize_survivor(&survivor[i]);
    }

    for (int day = 0; day < MAX_DAYS; day++) {
        printf("\nDay %d:\n", day + 1);

        for (int i = 0; i < MAX_HUMANS; i++) {
            survivor[i].days_survived++;
            print_resources(&survivor[i]);

            forage(&survivor[i]);
            consume_resources(&survivor[i]);

            if (rand() % 10 < 3) { // 30% chance of attack
                printf("Survivor %d is under attack!\n", i + 1);
                attack(&survivor[i]);
            }

            if (rand() % 10 < 2) { // 20% chance of needing medicine
                printf("Survivor %d is injured and needs medicine!\n", i + 1);
                use_medicine(&survivor[i]);
            }

            if (survivor[i].food <= 0) {
                printf("Survivor %d has died from starvation!\n", i + 1);
            }

            if (survivor[i].water <= 0) {
                printf("Survivor %d has died from dehydration!\n", i + 1);
            }
        }
    }

    printf("Apocalypse Simulation Ended. Survivors after %d days:\n", MAX_DAYS);
    for (int i = 0; i < MAX_HUMANS; i++) {
        if (survivor[i].food > 0 || survivor[i].water > 0) {
            print_resources(&survivor[i]);
        } else {
            printf("Survivor %d has perished.\n", i + 1);
        }
    }

    return 0;
}