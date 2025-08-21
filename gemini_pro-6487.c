//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct Scavenger {
    char name[20];
    int health;
    int ammo;
    int food;
    int water;
    struct Scavenger *next;
};

struct Scavenger *head = NULL;

void add_scavenger(char *name, int health, int ammo, int food, int water) {
    struct Scavenger *new_scavenger = (struct Scavenger *)malloc(sizeof(struct Scavenger));
    strcpy(new_scavenger->name, name);
    new_scavenger->health = health;
    new_scavenger->ammo = ammo;
    new_scavenger->food = food;
    new_scavenger->water = water;
    new_scavenger->next = NULL;

    if (head == NULL) {
        head = new_scavenger;
    } else {
        struct Scavenger *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_scavenger;
    }
}

void print_scavengers() {
    struct Scavenger *current = head;
    while (current != NULL) {
        printf("Name: %s\n", current->name);
        printf("Health: %d\n", current->health);
        printf("Ammo: %d\n", current->ammo);
        printf("Food: %d\n", current->food);
        printf("Water: %d\n", current->water);
        printf("\n");
        current = current->next;
    }
}

void scavenge(struct Scavenger *scavenger) {
    int found_food = rand() % 10;
    int found_water = rand() % 10;
    int found_ammo = rand() % 10;

    scavenger->food += found_food;
    scavenger->water += found_water;
    scavenger->ammo += found_ammo;
}

void encounter_raider(struct Scavenger *scavenger) {
    int raider_health = rand() % 10;
    int raider_ammo = rand() % 10;

    printf("You encounter a raider!\n");
    printf("Raider health: %d\n", raider_health);
    printf("Raider ammo: %d\n", raider_ammo);

    while (scavenger->health > 0 && raider_health > 0) {
        int scavenger_attack = rand() % 10;
        int raider_attack = rand() % 10;

        scavenger->health -= raider_attack;
        raider_health -= scavenger_attack;

        printf("Scavenger health: %d\n", scavenger->health);
        printf("Raider health: %d\n", raider_health);
    }

    if (scavenger->health <= 0) {
        printf("You have been killed by the raider!\n");
        remove_scavenger(scavenger);
    } else {
        printf("You have defeated the raider!\n");
        scavenge(scavenger);
    }
}

void remove_scavenger(struct Scavenger *scavenger) {
    if (scavenger == head) {
        head = head->next;
    } else {
        struct Scavenger *current = head;
        while (current->next != scavenger) {
            current = current->next;
        }
        current->next = scavenger->next;
    }
    free(scavenger);
}

int main() {
    srand(time(NULL));

    add_scavenger("John", 100, 10, 10, 10);
    add_scavenger("Mary", 100, 10, 10, 10);
    add_scavenger("Bob", 100, 10, 10, 10);

    print_scavengers();

    scavenge(head);

    print_scavengers();

    encounter_raider(head);

    print_scavengers();

    return 0;
}