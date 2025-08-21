//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER_SYMBOL '@'
#define EMPTY_SYMBOL '.'
#define WALL_SYMBOL '#'

typedef struct {
    int x, y, width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
int playerX, playerY;

void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || y == 0 || x == MAP_WIDTH - 1 || y == MAP_HEIGHT - 1) {
                map[y][x] = WALL_SYMBOL; // Boundary walls
            } else {
                map[y][x] = EMPTY_SYMBOL; // Empty space
            }
        }
    }
}

Room generateRoom() {
    Room room;
    room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.x = rand() % (MAP_WIDTH - room.width - 1) + 1; // Ensure room fits
    room.y = rand() % (MAP_HEIGHT - room.height - 1) + 1; // Ensure room fits
    return room;
}

bool placeRoom(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            if (map[y][x] != EMPTY_SYMBOL) {
                return false; // There is already a room here
            }
        }
    }
    
    // Place the room
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = EMPTY_SYMBOL; // Inside of the room
        }
    }
    return true;
}

void generateMap() {
    int roomsCreated = 0;
    while (roomsCreated < MAX_ROOMS) {
        Room room = generateRoom();
        if (placeRoom(room)) {
            roomsCreated++;
        }
    }
}

void placePlayer() {
    playerX = rand() % (MAP_WIDTH - 2) + 1; // Avoid boundaries
    playerY = rand() % (MAP_HEIGHT - 2) + 1; // Avoid boundaries
    while (map[playerY][playerX] != EMPTY_SYMBOL) {
        playerX = rand() % (MAP_WIDTH - 2) + 1;
        playerY = rand() % (MAP_HEIGHT - 2) + 1;
    }
    map[playerY][playerX] = PLAYER_SYMBOL; // Place player
}

void renderMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (map[newY][newX] != WALL_SYMBOL) {
        map[playerY][playerX] = EMPTY_SYMBOL; // Clear the old position
        playerX = newX;
        playerY = newY;
        map[playerY][playerX] = PLAYER_SYMBOL; // Move player
    }
}

int main() {
    srand(time(NULL));
    initializeMap();
    generateMap();
    placePlayer();

    char command;
    while (true) {
        system("clear"); // Clear the screen
        renderMap();
        printf("Move with WASD (W-up, A-left, S-down, D-right, Q-exit): ");
        command = getchar();
        getchar(); // Consume newline

        if (command == 'q' || command == 'Q') {
            printf("Exiting game...\n");
            break;
        } else if (command == 'w' || command == 'W') {
            movePlayer(0, -1);
        } else if (command == 's' || command == 'S') {
            movePlayer(0, 1);
        } else if (command == 'a' || command == 'A') {
            movePlayer(-1, 0);
        } else if (command == 'd' || command == 'D') {
            movePlayer(1, 0);
        }
    }

    return 0;
}