//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10
#define GHOST_ROOM 5

typedef struct {
    int x;
    int y;
} Room;

void initRooms(Room rooms[ROOMS]) {
    int i;
    for (i = 0; i < ROOMS; i++) {
        rooms[i].x = i;
        rooms[i].y = 0;
    }
}

void printRooms(Room rooms[ROOMS]) {
    int i;
    for (i = 0; i < ROOMS; i++) {
        printf("Room %d: (%d, %d)\n", i+1, rooms[i].x, rooms[i].y);
    }
}

void moveGhost(Room ghostRoom[1]) {
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;
    ghostRoom->x += dx;
    ghostRoom->y += dy;
    if (ghostRoom->x < 0) {
        ghostRoom->x = ROOMS - 1;
    } else if (ghostRoom->x >= ROOMS) {
        ghostRoom->x = 0;
    }
    if (ghostRoom->y < 0) {
        ghostRoom->y = 0;
    } else if (ghostRoom->y >= 3) {
        ghostRoom->y = 0;
    }
}

int main() {
    Room rooms[ROOMS];
    Room ghostRoom[1];
    initRooms(rooms);
    srand(time(NULL));
    ghostRoom->x = GHOST_ROOM;
    ghostRoom->y = 0;

    while (1) {
        system("clear");
        printRooms(rooms);
        printf("Ghost room: (%d, %d)\n", ghostRoom->x, ghostRoom->y);
        moveGhost(ghostRoom);
        sleep(1);
    }

    return 0;
}