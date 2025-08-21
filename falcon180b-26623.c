//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_GHOSTS 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    char name[20];
    Position pos;
} Room;

typedef struct {
    char name[20];
    Position pos;
} Item;

typedef struct {
    char name[20];
    Position pos;
} Ghost;

void generate_maze(Room rooms[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].pos.x = i;
        rooms[i].pos.y = rand() % MAX_ROOMS;
    }
}

void print_maze(Room rooms[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        for (j = 0; j < MAX_ROOMS; j++) {
            if (rooms[i].pos.x == j) {
                printf("+---");
            } else {
                printf("+   ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];
    Ghost ghosts[MAX_GHOSTS];

    generate_maze(rooms);
    print_maze(rooms);

    return 0;
}