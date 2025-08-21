//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_ITEMS 5
#define NUM_ENEMIES 3

typedef struct {
    char name[50];
    char description[100];
    int is_lit;
} Room;

typedef struct {
    char name[50];
    char description[100];
    int is_equipped;
} Item;

typedef struct {
    char name[50];
    int health;
    int attack_power;
} Enemy;

void generate_rooms() {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        Room room = {
           .name = "Room ",
           .description = "You are in a dark and mysterious room. ",
           .is_lit = 0
        };
        printf("Room %d: %s\n", i + 1, room.description);
    }
}

void generate_items() {
    int i;
    for (i = 0; i < NUM_ITEMS; i++) {
        Item item = {
           .name = "Item ",
           .description = "You found an item! ",
           .is_equipped = 0
        };
        printf("You found: %s\n", item.name);
    }
}

void generate_enemies() {
    int i;
    for (i = 0; i < NUM_ENEMIES; i++) {
        Enemy enemy = {
           .name = "Enemy ",
           .health = rand() % 10 + 1,
           .attack_power = rand() % 10 + 1
        };
        printf("You encountered an enemy: %s\n", enemy.name);
    }
}

int main() {
    srand(time(NULL));

    generate_rooms();
    generate_items();
    generate_enemies();

    return 0;
}
//