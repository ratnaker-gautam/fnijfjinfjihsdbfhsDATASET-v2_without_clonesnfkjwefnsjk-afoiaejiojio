//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VEHICLES 2
#define MAX_MOVES 3

typedef struct {
    char *name;
    int position;
} Vehicle;

void init_vehicle(Vehicle *v, char *name);
void display_position(Vehicle *v);
void move_vehicle(Vehicle *v, int steps);
void simulate_battle(Vehicle *v1, Vehicle *v2);

int main() {
    Vehicle montague, capulet;

    // Initialization
    init_vehicle(&montague, "Montague");
    init_vehicle(&capulet, "Capulet");

    // Display initial positions
    display_position(&montague);
    display_position(&capulet);

    // Simulation of movements
    for (int i = 0; i < MAX_MOVES; i++) {
        printf("\nAct %d: The fierce conflict arises...\n", i + 1);
        move_vehicle(&montague, 1 + rand() % 3); // Random movement between 1 and 3
        move_vehicle(&capulet, 1 + rand() % 3);

        // Display positions after movement
        display_position(&montague);
        display_position(&capulet);
    }

    printf("\nFinal act: The battle of dear foes commences...\n");
    simulate_battle(&montague, &capulet);
    return 0;
}

void init_vehicle(Vehicle *v, char *name) {
    v->name = name;
    v->position = 0;
}

void display_position(Vehicle *v) {
    printf("%s Vehicle is at position: %d\n", v->name, v->position);
}

void move_vehicle(Vehicle *v, int steps) {
    v->position += steps;
    printf("%s moves forward by %d steps.\n", v->name, steps);
}

void simulate_battle(Vehicle *v1, Vehicle *v2) {
    if (v1->position > v2->position) {
        printf("%s triumphs over %s!\n", v1->name, v2->name);
    } else if (v2->position > v1->position) {
        printf("%s triumphs over %s!\n", v2->name, v1->name);
    } else {
        printf("Alas, a draw! Neither %s nor %s claim victory!\n", v1->name, v2->name);
    }
}