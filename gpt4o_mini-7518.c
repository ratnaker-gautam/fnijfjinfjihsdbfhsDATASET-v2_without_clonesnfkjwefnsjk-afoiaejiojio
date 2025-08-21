//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 2
#define ROOM_MAX_SIZE 4
#define EMPTY_TILE '.'
#define WALL_TILE '#'
#define PLAYER_TILE '@'
#define ENEMY_TILE 'E'
#define ITEM_TILE 'I'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int health;
} Player;

typedef struct {
    Position position;
    int health;
} Enemy;

char map[MAP_WIDTH][MAP_HEIGHT];
Player player;
Enemy enemies[MAX_ROOMS];
int enemyCount = 0;

void initializeMap() {
    for (int x = 0; x < MAP_WIDTH; x++)
        for (int y = 0; y < MAP_HEIGHT; y++)
            map[x][y] = EMPTY_TILE;
}

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player.position.x && y == player.position.y)
                printf("%c", PLAYER_TILE);
            else
                printf("%c", map[x][y]);
        }
        printf("\n");
    }
}

void generateRooms() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int roomWidth = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        int roomHeight = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        int roomX = rand() % (MAP_WIDTH - roomWidth);
        int roomY = rand() % (MAP_HEIGHT - roomHeight);
        
        for (int x = roomX; x < roomX + roomWidth; x++)
            for (int y = roomY; y < roomY + roomHeight; y++)
                map[x][y] = EMPTY_TILE;

        // Place an enemy
        if (enemyCount < MAX_ROOMS) {
            enemies[enemyCount].position.x = roomX + (rand() % roomWidth);
            enemies[enemyCount].position.y = roomY + (rand() % roomHeight);
            enemies[enemyCount].health = 3; // Sample health
            enemyCount++;
            map[enemies[enemyCount - 1].position.x][enemies[enemyCount - 1].position.y] = ENEMY_TILE;
        }
    }
}

int movePlayer(int dx, int dy) {
    int newX = player.position.x + dx;
    int newY = player.position.y + dy;

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (map[newX][newY] != WALL_TILE) {
            player.position.x = newX;
            player.position.y = newY;
            return 1; // Move successful
        }
    }
    return 0; // Move failed
}

void takeTurn() {
    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].health > 0) {
            // Simple AI: move towards player
            if (enemies[i].position.x < player.position.x) enemies[i].position.x++;
            else if (enemies[i].position.x > player.position.x) enemies[i].position.x--;

            if (enemies[i].position.y < player.position.y) enemies[i].position.y++;
            else if (enemies[i].position.y > player.position.y) enemies[i].position.y--;

            // Check for attack
            if (enemies[i].position.x == player.position.x && enemies[i].position.y == player.position.y) {
                printf("An enemy attacks!\n");
                // For simplicity, we don't reduce player health
            }
        }
    }
}

int main() {
    player.position.x = 1;
    player.position.y = 1;
    player.health = 10; // Sample Player health

    initializeMap();
    generateRooms();

    while (1) {
        drawMap();
        printf("Enter move (w/a/s/d): ");
        char input = getchar();
        getchar(); // consume newline

        if (input == 'w') movePlayer(0, -1);
        else if (input == 'a') movePlayer(-1, 0);
        else if (input == 's') movePlayer(0, 1);
        else if (input == 'd') movePlayer(1, 0);
        else if (input == 'q') break; // Quit

        takeTurn();
    }

    return 0;
}