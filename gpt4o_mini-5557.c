//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_SIZE 3
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define MONSTER 'M'

typedef struct {
    int x, y;
    char symbol;
} Entity;

char dungeon[MAP_HEIGHT][MAP_WIDTH];

void initializeDungeon() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
}

void createRoom(int x, int y) {
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            if (x + i < MAP_HEIGHT && y + j < MAP_WIDTH) {
                dungeon[x + i][y + j] = EMPTY;
            }
        }
    }
}

void generateDungeon() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int x = rand() % (MAP_HEIGHT - ROOM_SIZE);
        int y = rand() % (MAP_WIDTH - ROOM_SIZE);
        createRoom(x, y);
    }
    
    // Add walls
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (dungeon[i][j] == EMPTY) {
                int wallCount = 0;
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if ((dx != 0 || dy != 0) && (i + dx >= 0 && i + dx < MAP_HEIGHT && j + dy >= 0 && j + dy < MAP_WIDTH) && 
                            dungeon[i + dx][j + dy] == EMPTY) {
                            wallCount++;
                        }
                    }
                }
                if (wallCount > 0) {
                    dungeon[i][j] = WALL;
                }
            }
        }
    }
}

void displayDungeon(Entity player) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("%c", player.symbol);
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int movePlayer(Entity *player, int dx, int dy) {
    int newX = player->x + dx;
    int newY = player->y + dy;

    if (newX < 0 || newX >= MAP_WIDTH || newY < 0 || newY >= MAP_HEIGHT) {
        return 0; // Invalid move
    }

    if (dungeon[newY][newX] == WALL) {
        return 0; // Collides with a wall
    }

    player->x = newX;
    player->y = newY;
    return 1; // Move successful
}

int main() {
    initializeDungeon();
    generateDungeon();

    Entity player = {1, 1, PLAYER};
    dungeon[player.y][player.x] = PLAYER;

    char input;
    while (1) {
        displayDungeon(player);
        printf("Move (WASD): ");
        scanf(" %c", &input);
        switch (input) {
            case 'w': movePlayer(&player, 0, -1); break;
            case 's': movePlayer(&player, 0, 1); break;
            case 'a': movePlayer(&player, -1, 0); break;
            case 'd': movePlayer(&player, 1, 0); break;
            case 'q': return 0; // Quit game
            default: printf("Invalid input!\n"); break;
        }
    }

    return 0;
}