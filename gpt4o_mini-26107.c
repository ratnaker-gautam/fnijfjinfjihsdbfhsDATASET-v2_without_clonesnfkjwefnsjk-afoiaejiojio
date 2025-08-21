//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define ROOM_COUNT 5
#define MAX_ROOM_SIZE 5
#define EMPTY ' '
#define WALL '#'

typedef struct {
    int x, y, width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = EMPTY;
        }
    }
}

void drawMap() {
    system("clear");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void createRoom(Room *room) {
    room->width = rand() % MAX_ROOM_SIZE + 2;
    room->height = rand() % MAX_ROOM_SIZE + 2;
    room->x = rand() % (MAP_WIDTH - room->width - 1) + 1;
    room->y = rand() % (MAP_HEIGHT - room->height - 1) + 1;

    for (int i = room->y; i < room->y + room->height; i++) {
        for (int j = room->x; j < room->x + room->width; j++) {
            map[i][j] = (rand() % 2) ? '.' : '*'; // Random room content
        }
    }

    // Add walls
    for (int j = room->x - 1; j <= room->x + room->width; j++) {
        map[room->y - 1][j] = WALL;
        map[room->y + room->height][j] = WALL;
    }
    for (int i = room->y - 1; i <= room->y + room->height; i++) {
        map[i][room->x - 1] = WALL;
        map[i][room->x + room->width] = WALL;
    }
}

void generateDungeon() {
    for (int i = 0; i < ROOM_COUNT; i++) {
        Room room;
        createRoom(&room);
    }
}

int main() {
    srand(time(NULL));
    initializeMap();
    generateDungeon();

    char input;
    do {
        drawMap();
        printf("Press 'q' to quit. \n");
        input = getchar();
        getchar(); // Consume the newline character
    } while (input != 'q');

    return 0;
}