//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char icon;
} Entity;

typedef struct {
    char tiles[MAP_HEIGHT][MAP_WIDTH];
    Entity player;
} GameMap;

void initializeMap(GameMap *gameMap) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            gameMap->tiles[y][x] = '.';
        }
    }

    gameMap->player.icon = '@';
    gameMap->player.pos.x = MAP_WIDTH / 2;
    gameMap->player.pos.y = MAP_HEIGHT / 2;
    gameMap->tiles[gameMap->player.pos.y][gameMap->player.pos.x] = gameMap->player.icon;
}

void drawMap(const GameMap *gameMap) {
    system("clear");  // Use "cls" for Windows
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(gameMap->tiles[y][x]);
        }
        putchar('\n');
    }
}

void placeRandomRoom(GameMap *gameMap) {
    int roomX = rand() % (MAP_WIDTH - 3);
    int roomY = rand() % (MAP_HEIGHT - 3);
    
    for (int y = roomY; y < roomY + 3; y++) {
        for (int x = roomX; x < roomX + 3; x++) {
            if (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT) {
                gameMap->tiles[y][x] = '#';  // Room tile
            }
        }
    }
}

void generateDungeon(GameMap *gameMap) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        placeRandomRoom(gameMap);
    }
}

void movePlayer(GameMap *gameMap, int dx, int dy) {
    int newX = gameMap->player.pos.x + dx;
    int newY = gameMap->player.pos.y + dy;

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (gameMap->tiles[newY][newX] != '#') { // Cannot move into a wall
            gameMap->tiles[gameMap->player.pos.y][gameMap->player.pos.x] = '.'; // Clear old position
            gameMap->player.pos.x = newX;
            gameMap->player.pos.y = newY;
            gameMap->tiles[newY][newX] = gameMap->player.icon; // Update new position
        }
    }
}

void processInput(GameMap *gameMap) {
    char input;
    printf("Move (WASD keys): ");
    scanf(" %c", &input);
    switch (input) {
        case 'w': movePlayer(gameMap, 0, -1); break;
        case 's': movePlayer(gameMap, 0, 1); break;
        case 'a': movePlayer(gameMap, -1, 0); break;
        case 'd': movePlayer(gameMap, 1, 0); break;
        default: printf("Invalid input!\n"); break;
    }
}

int main() {
    srand(time(NULL));
    GameMap gameMap;
    initializeMap(&gameMap);
    generateDungeon(&gameMap);

    while (1) {
        drawMap(&gameMap);
        processInput(&gameMap);
    }

    return 0;
}