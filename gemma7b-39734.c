//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int attack_power;
} Ghost;

Ghost ghouls[MAX_GHOULS];

void initialize_ghosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghouls[i].name[0] = '\0';
        ghouls[i].room = -1;
        ghouls[i].health = 100;
        ghouls[i].attack_power = 0;
    }
}

void add_ghost(char *name, int room, int health, int attack_power) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghouls[i].name[0] == '\0') {
            strcpy(ghouls[i].name, name);
            ghouls[i].room = room;
            ghouls[i].health = health;
            ghouls[i].attack_power = attack_power;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void haunt_house() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghouls[i].room != -1) {
            printf("Ghost: %s, Room: %d, Health: %d, Attack Power: %d\n", ghouls[i].name, ghouls[i].room, ghouls[i].health, ghouls[i].attack_power);
        }
    }
}

int main() {
    initialize_ghosts();
    add_ghost("Jack", 1, 80, 15);
    add_ghost("Mary", 2, 60, 10);
    add_ghost("Sam", 3, 40, 5);

    haunt_house();

    return 0;
}