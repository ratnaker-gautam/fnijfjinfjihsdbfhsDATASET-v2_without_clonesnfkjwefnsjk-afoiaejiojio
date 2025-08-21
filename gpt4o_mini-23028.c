//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOM_MAX 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER '@'
#define EMPTY '.'
#define WALL '#'
#define ENEMY 'E'
#define TREASURE 'T'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
} Player;

typedef struct {
    Position pos;
} Enemy;

typedef struct {
    Position pos;
} Treasure;

char map[MAP_HEIGHT][MAP_WIDTH];

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = WALL;
        }
    }
}

void placeRoom(int roomWidth, int roomHeight, int startX, int startY) {
    for (int y = startY; y < startY + roomHeight; y++) {
        for (int x = startX; x < startX + roomWidth; x++) {
            map[y][x] = EMPTY;
        }
    }
}

void generateRoom() {
    for (int i = 0; i < NUM_ROOM_MAX; i++) {
        int roomWidth = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int roomHeight = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int startX = rand() % (MAP_WIDTH - roomWidth - 1) + 1;
        int startY = rand() % (MAP_HEIGHT - roomHeight - 1) + 1;

        placeRoom(roomWidth, roomHeight, startX, startY);
    }
}

void placePlayer(Player* player) {
    player->pos.x = rand() % (MAP_WIDTH - 1) + 1;
    player->pos.y = rand() % (MAP_HEIGHT - 1) + 1;
    map[player->pos.y][player->pos.x] = PLAYER;
}

void placeEnemy(Enemy* enemy) {
    enemy->pos.x = rand() % (MAP_WIDTH - 1) + 1;
    enemy->pos.y = rand() % (MAP_HEIGHT - 1) + 1;
    map[enemy->pos.y][enemy->pos.x] = ENEMY;
}

void placeTreasure(Treasure* treasure) {
    treasure->pos.x = rand() % (MAP_WIDTH - 1) + 1;
    treasure->pos.y = rand() % (MAP_HEIGHT - 1) + 1;
    map[treasure->pos.y][treasure->pos.x] = TREASURE;
}

void printMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void movePlayer(Player* player, char direction) {
    int newX = player->pos.x;
    int newY = player->pos.y;

    if (direction == 'w' && newY > 1) newY--;
    if (direction == 's' && newY < MAP_HEIGHT - 2) newY++;
    if (direction == 'a' && newX > 1) newX--;
    if (direction == 'd' && newX < MAP_WIDTH - 2) newX++;

    if (map[newY][newX] == EMPTY || map[newY][newX] == TREASURE) {
        map[player->pos.y][player->pos.x] = EMPTY;
        player->pos.x = newX;
        player->pos.y = newY;
        map[player->pos.y][player->pos.x] = PLAYER;
    } else if (map[newY][newX] == ENEMY) {
        printf("You encountered an enemy! Game Over.\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    Player player;
    Enemy enemy;
    Treasure treasure;

    initializeMap();
    generateRoom();
    placePlayer(&player);
    placeEnemy(&enemy);
    placeTreasure(&treasure);

    printMap();

    char command;
    while (1) {
        printf("Enter command (w/a/s/d to move, q to quit): ");
        command = getchar();
        getchar();  // consume newline
        
        if (command == 'q') break;
        movePlayer(&player, command);
        printMap();
    }

    return 0;
}