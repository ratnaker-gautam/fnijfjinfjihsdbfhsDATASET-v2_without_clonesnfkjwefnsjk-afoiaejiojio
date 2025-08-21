//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5
#define ROOM_HEIGHT 50
#define ROOM_WIDTH 50

struct Room {
    int x;
    int y;
    int width;
    int height;
    int ghostCount;
    int doorCount;
    int lightCount;
};

void printRoom(struct Room *room) {
    int ghostCount = room->ghostCount;
    int doorCount = room->doorCount;
    int lightCount = room->lightCount;

    printf("Room %d - X: %d Y: %d Width: %d Height: %d Ghosts: %d Doors: %d Lights: %d\n",
           room->x, room->y, room->width, room->height, ghostCount, doorCount, lightCount);
}

void printHouse(struct Room *house) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (house[i].ghostCount > 0) {
            printf("Ghost sighting in Room %d\n", house[i].x);
        }
    }
}

int main() {
    struct Room house[MAX_ROOMS];
    int i, j, k;

    srand(time(NULL));

    for (i = 0; i < MAX_ROOMS; i++) {
        house[i].x = rand() % MAX_ROOMS;
        house[i].y = rand() % MAX_ROOMS;
        house[i].width = rand() % (ROOM_WIDTH + 1);
        house[i].height = rand() % (ROOM_HEIGHT + 1);
        house[i].ghostCount = rand() % 5 + 1;
        house[i].doorCount = rand() % 5 + 1;
        house[i].lightCount = rand() % 5 + 1;
    }

    for (i = 0; i < MAX_ROOMS; i++) {
        printRoom(&house[i]);
        printf("\n");
    }

    printHouse(house);

    return 0;
}