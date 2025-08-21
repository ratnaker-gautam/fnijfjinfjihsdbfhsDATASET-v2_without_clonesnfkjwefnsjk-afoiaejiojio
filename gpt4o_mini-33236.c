//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define MAX_ROOM_SIZE 6
#define MIN_ROOM_SIZE 3
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define TREASURE 'T'
#define MONSTER 'M'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int width, height;
} Room;

char dungeon[WIDTH][HEIGHT];

void clearDungeon() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
}

void createRoom(Room room) {
    for (int i = room.pos.x; i < room.pos.x + room.width; i++) {
        for (int j = room.pos.y; j < room.pos.y + room.height; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
    
    for (int i = room.pos.x; i < room.pos.x + room.width + 1; i++) {
        dungeon[i][room.pos.y] = WALL;
        dungeon[i][room.pos.y + room.height] = WALL;
    }
    
    for (int j = room.pos.y; j < room.pos.y + room.height + 1; j++) {
        dungeon[room.pos.x][j] = WALL;
        dungeon[room.pos.x + room.width][j] = WALL;
    }
}

void placeEntity(char entity, int x, int y) {
    if (dungeon[x][y] == EMPTY) {
        dungeon[x][y] = entity;
    }
}

Room generateRandomRoom() {
    Room room;
    room.width = rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE + 1) + MIN_ROOM_SIZE;
    room.height = rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE + 1) + MIN_ROOM_SIZE;
    room.pos.x = rand() % (WIDTH - room.width - 1);
    room.pos.y = rand() % (HEIGHT - room.height - 1);
    
    return room;
}

void generateDungeon() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room = generateRandomRoom();
        createRoom(room);
    }

    // Place player and entities
    placeEntity(PLAYER, rand() % WIDTH, rand() % HEIGHT);
    placeEntity(TREASURE, rand() % WIDTH, rand() % HEIGHT);
    placeEntity(MONSTER, rand() % WIDTH, rand() % HEIGHT);
}

void printDungeon() {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(0));
    clearDungeon();
    generateDungeon();
    printDungeon();
    
    return 0;
}