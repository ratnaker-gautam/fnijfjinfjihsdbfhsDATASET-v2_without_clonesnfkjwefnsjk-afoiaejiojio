//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[DUNGEON_WIDTH][DUNGEON_HEIGHT];
Room rooms[MAX_ROOMS];

void initializeDungeon() {
    for (int x = 0; x < DUNGEON_WIDTH; x++) {
        for (int y = 0; y < DUNGEON_HEIGHT; y++) {
            dungeon[x][y] = '#'; // wall
        }
    }
}

bool doesOverlap(Room newRoom) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room existingRoom = rooms[i];
        if (existingRoom.width > 0) { // Check if room is used
            if (newRoom.x < existingRoom.x + existingRoom.width &&
                newRoom.x + newRoom.width > existingRoom.x &&
                newRoom.y < existingRoom.y + existingRoom.height &&
                newRoom.height + newRoom.y > existingRoom.y) {
                return true;
            }
        }
    }
    return false;
}

void createRoom(Room room) {
    for (int x = room.x; x < room.x + room.width; x++) {
        for (int y = room.y; y < room.y + room.height; y++) {
            dungeon[x][y] = '.'; // floor
        }
    }
}

void placeRooms() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room newRoom;
        newRoom.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        newRoom.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        newRoom.x = rand() % (DUNGEON_WIDTH - newRoom.width - 1);
        newRoom.y = rand() % (DUNGEON_HEIGHT - newRoom.height - 1);

        if (!doesOverlap(newRoom)) {
            createRoom(newRoom);
            rooms[i] = newRoom; // Store the room
        }
    }
}

void printDungeon() {
    for (int x = 0; x < DUNGEON_WIDTH; x++) {
        for (int y = 0; y < DUNGEON_HEIGHT; y++) {
            putchar(dungeon[x][y]);
        }
        putchar('\n');
    }
}

void placePlayer(int* px, int* py) {
    do {
        *px = rand() % DUNGEON_WIDTH;
        *py = rand() % DUNGEON_HEIGHT;
    } while (dungeon[*px][*py] != '.');
}

int main() {
    int playerX, playerY;
    initializeDungeon();
    placeRooms();
    placePlayer(&playerX, &playerY);

    char command;
    while (true) {
        system("clear");
        printDungeon();
        printf("You are at (%d, %d). Enter command (w/a/s/d to move, q to quit): ", playerX, playerY);
        scanf(" %c", &command);

        int newX = playerX;
        int newY = playerY;

        if (command == 'w') newY--;
        else if (command == 's') newY++;
        else if (command == 'a') newX--;
        else if (command == 'd') newX++;
        else if (command == 'q') break;

        if (newX >= 0 && newX < DUNGEON_WIDTH && newY >= 0 && newY < DUNGEON_HEIGHT && dungeon[newX][newY] == '.') {
            playerX = newX;
            playerY = newY;
        } else {
            printf("You can't move there!\n");
            getchar(); // Wait for input
        }
    }

    return 0;
}