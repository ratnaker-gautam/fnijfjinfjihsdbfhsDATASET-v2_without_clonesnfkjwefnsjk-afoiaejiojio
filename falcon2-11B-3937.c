//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ITEMS 50

struct Room {
    char name[20];
    int type;
    int items[MAX_ITEMS];
    int num_items;
    int doors[MAX_ROOMS];
    int num_doors;
    int monsters[MAX_ROOMS];
    int num_monsters;
};

struct Item {
    char name[20];
    int effect;
};

struct Monster {
    char name[20];
    int health;
    int damage;
};

struct Game {
    struct Room rooms[MAX_ROOMS];
    int num_rooms;
    struct Item items[MAX_ITEMS];
    int num_items;
    struct Monster monsters[MAX_ROOMS];
    int num_monsters;
};

int main(int argc, char *argv[]) {
    struct Game game;
    int i, j;

    srand(time(NULL));

    game.num_rooms = 10;
    game.num_items = 15;
    game.num_monsters = 5;

    for (i = 0; i < game.num_rooms; i++) {
        sprintf(game.rooms[i].name, "Room %d", i + 1);
        game.rooms[i].type = rand() % 3 + 1;
        game.rooms[i].num_items = rand() % 3 + 1;
        game.rooms[i].num_doors = rand() % 3 + 1;
        game.rooms[i].num_monsters = rand() % 2 + 1;

        for (j = 0; j < game.rooms[i].num_items; j++) {
            sprintf(game.items[j].name, "Item %d", j + 1);
            game.items[j].effect = rand() % 3 + 1;
        }

        for (j = 0; j < game.rooms[i].num_doors; j++) {
            game.rooms[i].doors[j] = rand() % game.num_rooms;
        }

        for (j = 0; j < game.rooms[i].num_monsters; j++) {
            sprintf(game.monsters[j].name, "Monster %d", j + 1);
            game.monsters[j].health = rand() % 20 + 1;
            game.monsters[j].damage = rand() % 10 + 1;
        }
    }

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are in a dark room with two doors. Do you:\n");
    printf("1. Go through door 1.\n");
    printf("2. Go through door 2.\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You see a ghost and die.\n");
    } else if (choice == 2) {
        printf("You find a treasure chest and win.\n");
    } else {
        printf("Invalid choice. You die.\n");
    }

    return 0;
}