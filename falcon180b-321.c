//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 10
#define GHOST_COUNT 3

typedef struct {
    int x;
    int y;
    char symbol;
} Room;

typedef struct {
    int x;
    int y;
    char symbol;
    int is_ghost;
} Ghost;

Room rooms[ROOM_COUNT];
Ghost ghosts[GHOST_COUNT];

void generate_rooms() {
    for (int i = 0; i < ROOM_COUNT; i++) {
        rooms[i].x = rand() % 20 + 1;
        rooms[i].y = rand() % 20 + 1;
        rooms[i].symbol = '.';
    }
}

void generate_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        Ghost ghost;
        ghost.x = rand() % 20 + 1;
        ghost.y = rand() % 20 + 1;
        ghost.symbol = 'G';
        ghost.is_ghost = 1;
        ghosts[i] = ghost;
    }
}

void print_room(Room room) {
    printf("%c ", room.symbol);
}

void print_ghost(Ghost ghost) {
    printf("%c ", ghost.symbol);
}

void print_house() {
    for (int i = 0; i < ROOM_COUNT; i++) {
        print_room(rooms[i]);
    }
    printf("\n");
    for (int i = 0; i < GHOST_COUNT; i++) {
        print_ghost(ghosts[i]);
    }
}

int main() {
    srand(time(NULL));
    generate_rooms();
    generate_ghosts();

    while (1) {
        system("clear");
        print_house();
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}