//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_ITEMS 10
#define MAX_MONSTERS 10
#define MAX_PLAYERS 1

typedef struct {
    int x, y;
    int items[MAX_ITEMS];
    int monsters[MAX_MONSTERS];
} Room;

typedef struct {
    int x, y;
    int health;
    int attack;
} Player;

typedef struct {
    int x, y;
    int health;
    int attack;
} Monster;

typedef struct {
    int x, y;
    int type;
} Item;

void generate_map(Room rooms[MAX_ROOMS]) {
    int i, j, count = 0;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].x = i % MAX_ROOM_SIZE;
        rooms[i].y = i / MAX_ROOM_SIZE;
        rooms[i].items[0] = -1;
        rooms[i].monsters[0] = -1;
    }
    srand(time(NULL));
    for (i = 0; i < MAX_ITEMS; i++) {
        do {
            j = rand() % MAX_ROOMS;
        } while (rooms[j].items[0]!= -1);
        rooms[j].items[0] = i;
        count++;
    }
    for (i = 0; i < MAX_MONSTERS; i++) {
        do {
            j = rand() % MAX_ROOMS;
        } while (rooms[j].monsters[0]!= -1);
        rooms[j].monsters[0] = i;
    }
}

void print_map(Room rooms[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        for (j = 0; j < MAX_ROOM_SIZE; j++) {
            printf(" ");
        }
        printf("\n");
    }
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].items[0]!= -1) {
            printf("I ");
        } else {
            printf("  ");
        }
        if (rooms[i].monsters[0]!= -1) {
            printf("M ");
        } else {
            printf("  ");
        }
        printf("\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    generate_map(rooms);
    print_map(rooms);
    return 0;
}