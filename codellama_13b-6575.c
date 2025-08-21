//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: Linus Torvalds
/*
 * Haunted House Simulator
 *
 * A program that simulates a haunted house, complete with
 * ghostly apparitions and eerie sounds.
 *
 * Written in C by Linus Torvalds
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROOMS 5
#define MAX_GHOSTS 10

struct ghost {
    int x, y;
    char *name;
    int health;
    int speed;
    int strength;
};

struct room {
    char *name;
    int num_ghosts;
    struct ghost *ghosts;
};

struct haunted_house {
    int num_rooms;
    struct room *rooms;
};

void print_ghosts(struct haunted_house *house) {
    for (int i = 0; i < house->num_rooms; i++) {
        for (int j = 0; j < house->rooms[i].num_ghosts; j++) {
            printf("Ghost %s: (%d, %d)\n", house->rooms[i].ghosts[j].name,
                                          house->rooms[i].ghosts[j].x,
                                          house->rooms[i].ghosts[j].y);
        }
    }
}

void move_ghosts(struct haunted_house *house) {
    for (int i = 0; i < house->num_rooms; i++) {
        for (int j = 0; j < house->rooms[i].num_ghosts; j++) {
            house->rooms[i].ghosts[j].x += house->rooms[i].ghosts[j].speed;
            house->rooms[i].ghosts[j].y += house->rooms[i].ghosts[j].speed;
        }
    }
}

void update_ghosts(struct haunted_house *house) {
    for (int i = 0; i < house->num_rooms; i++) {
        for (int j = 0; j < house->rooms[i].num_ghosts; j++) {
            house->rooms[i].ghosts[j].health -= 1;
        }
    }
}

void main() {
    struct haunted_house house;
    struct ghost ghosts[MAX_GHOSTS];
    struct room rooms[NUM_ROOMS];

    /* Initialize the ghosts */
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].x = 0;
        ghosts[i].y = 0;
        ghosts[i].name = "Ghost";
        ghosts[i].health = 100;
        ghosts[i].speed = 1;
        ghosts[i].strength = 10;
    }

    /* Initialize the rooms */
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].name = "Room";
        rooms[i].num_ghosts = 0;
        rooms[i].ghosts = NULL;
    }

    /* Initialize the haunted house */
    house.num_rooms = NUM_ROOMS;
    house.rooms = rooms;

    /* Simulate the haunted house */
    while (1) {
        print_ghosts(&house);
        move_ghosts(&house);
        update_ghosts(&house);
    }
}