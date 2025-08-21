//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Room rooms[MAX_ROOMS];
int roomCount = 0;

void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Wall
        }
    }
}

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int canPlaceRoom(int width, int height, int startX, int startY) {
    if (startX + width >= MAP_WIDTH || startY + height >= MAP_HEIGHT) {
        return 0; // Out of bounds
    }
    for (int y = startY; y < startY + height; y++) {
        for (int x = startX; x < startX + width; x++) {
            if (map[y][x] != '#') {
                return 0; // Collision with existing room
            }
        }
    }
    return 1;
}

void placeRoom(int width, int height, int startX, int startY) {
    for (int y = startY; y < startY + height; y++) {
        for (int x = startX; x < startX + width; x++) {
            map[y][x] = '.'; // Floor
        }
    }
    rooms[roomCount].position.x = startX;
    rooms[roomCount].position.y = startY;
    rooms[roomCount].width = width;
    rooms[roomCount].height = height;
    roomCount++;
}

void generateRooms() {
    srand(time(NULL));
    while (roomCount < MAX_ROOMS) {
        int width = rand() % 4 + 3; // Room width: 3-6
        int height = rand() % 3 + 3; // Room height: 3-5
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        if (canPlaceRoom(width, height, x, y)) {
            placeRoom(width, height, x, y);
        }
    }
}

void movePlayer(Position *player, char direction) {
    int newX = player->x;
    int newY = player->y;

    switch (direction) {
        case 'w': newY--; break; // Move up
        case 's': newY++; break; // Move down
        case 'a': newX--; break; // Move left
        case 'd': newX++; break; // Move right
    }

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && map[newY][newX] == '.') {
        player->x = newX;
        player->y = newY;
    }
}

int main() {
    Position player = {1, 1}; // Starting position of the player
    char command;

    initializeMap();
    generateRooms();

    while (1) {
        system("clear"); // Clear the console
        map[player.y][player.x] = '@'; // Player symbol
        drawMap();
        map[player.y][player.x] = '.'; // Restore floor after drawing

        printf("Move (WASD to move, Q to quit): ");
        command = getchar();
        getchar(); // To consume the newline character

        if (command == 'q') {
            break;
        } else {
            movePlayer(&player, command);
        }
    }

    return 0;
}