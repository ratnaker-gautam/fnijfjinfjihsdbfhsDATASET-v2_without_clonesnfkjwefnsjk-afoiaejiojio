//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 5
#define PLAYER_SYMBOL '@'
#define WALL_SYMBOL '#'
#define EMPTY_SYMBOL ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    char symbol;
} Entity;

char dungeon[HEIGHT][WIDTH];
Entity player;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = WALL_SYMBOL;
        }
    }
}

void generateRandomRoom(int roomCount) {
    int roomsGenerated = 0;

    while (roomsGenerated < roomCount) {
        int roomX = rand() % (WIDTH - ROOM_WIDTH - 1) + 1;
        int roomY = rand() % (HEIGHT - ROOM_HEIGHT - 1) + 1;

        // Check for overlapping rooms
        bool overlap = false;
        for (int y = roomY; y < roomY + ROOM_HEIGHT; y++) {
            for (int x = roomX; x < roomX + ROOM_WIDTH; x++) {
                if (dungeon[y][x] == EMPTY_SYMBOL) {
                    overlap = true;
                }
            }
        }

        if (!overlap) {
            // Create the room
            for (int y = roomY; y < roomY + ROOM_HEIGHT; y++) {
                for (int x = roomX; x < roomX + ROOM_WIDTH; x++) {
                    dungeon[y][x] = EMPTY_SYMBOL;
                }
            }
            roomsGenerated++;
        }
    }
}

void placePlayer() {
    while (true) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;

        if (dungeon[y][x] == EMPTY_SYMBOL) {
            player.position.x = x;
            player.position.y = y;
            player.symbol = PLAYER_SYMBOL;
            dungeon[y][x] = player.symbol;
            break;
        }
    }
}

void renderDungeon() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(char direction) {
    int newX = player.position.x;
    int newY = player.position.y;

    switch (direction) {
        case 'w': newY--; break; // Up
        case 's': newY++; break; // Down
        case 'a': newX--; break; // Left
        case 'd': newX++; break; // Right
    }

    // If the new position is within bounds and is empty
    if (newY > 0 && newY < HEIGHT - 1 && newX > 0 && newX < WIDTH - 1 && dungeon[newY][newX] == EMPTY_SYMBOL) {
        dungeon[player.position.y][player.position.x] = EMPTY_SYMBOL; // Clear old position
        player.position.x = newX;
        player.position.y = newY;
        dungeon[newY][newX] = player.symbol; // Set new position
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    generateRandomRoom(MAX_ROOMS);
    placePlayer();

    char input;
    while (true) {
        renderDungeon();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);
        if (input == 'q') break; // Quit the game
        movePlayer(input);
    }

    return 0;
}