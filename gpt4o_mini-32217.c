//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 5

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[MAX_ROOMS];

void initializeDungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++)
        for (int j = 0; j < DUNGEON_WIDTH; j++)
            dungeon[i][j] = '#'; // Wall
}

int placeRoom(Room room) {
    for (int i = room.y; i < room.y + room.height; i++)
        for (int j = room.x; j < room.x + room.width; j++)
            if (i < 0 || i >= DUNGEON_HEIGHT || j < 0 || j >= DUNGEON_WIDTH || dungeon[i][j] != '#')
                return 0; // Collision detected
    for (int i = room.y; i < room.y + room.height; i++)
        for (int j = room.x; j < room.x + room.width; j++)
            dungeon[i][j] = '.'; // Floor
    return 1;
}

void generateDungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room newRoom;
        newRoom.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        newRoom.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        newRoom.x = rand() % (DUNGEON_WIDTH - newRoom.width);
        newRoom.y = rand() % (DUNGEON_HEIGHT - newRoom.height);

        if (placeRoom(newRoom)) {
            rooms[i] = newRoom;
        }
    }
}

void printDungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++)
            putchar(dungeon[i][j]);
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    generateDungeon();
    printDungeon();
    
    printf("Welcome to the Dungeon!\n");
    char command;
    int playerX = 1, playerY = 1; // Initial player position
    dungeon[playerY][playerX] = '@'; // Player representation
    
    while (1) {
        printf("Use WASD to move (w: up, a: left, s: down, d: right) or q to quit: ");
        scanf(" %c", &command);
        dungeon[playerY][playerX] = '.'; // Clear previous position
        
        if (command == 'w' && playerY > 0) playerY--;
        else if (command == 's' && playerY < DUNGEON_HEIGHT - 1) playerY++;
        else if (command == 'a' && playerX > 0) playerX--;
        else if (command == 'd' && playerX < DUNGEON_WIDTH - 1) playerX++;
        else if (command == 'q') break; // Quit the game

        dungeon[playerY][playerX] = '@'; // Update position
        printDungeon(); // Print the dungeon after moving
    }

    printf("Thank you for playing!\n");
    return 0;
}