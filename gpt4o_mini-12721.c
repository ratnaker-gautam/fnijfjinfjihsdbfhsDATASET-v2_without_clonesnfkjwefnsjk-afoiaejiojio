//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ENEMIES 5
#define MAX_ROOMS 3
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int health;
    char symbol;
} Entity;

typedef struct {
    Position pos;
    int width, height;
} Room;

char gameMap[MAP_HEIGHT][MAP_WIDTH];
Entity player;
Entity enemies[NUM_ENEMIES];
Room rooms[MAX_ROOMS];
int roomCount = 0;

void initializeGame() {
    player.pos.x = 1;
    player.pos.y = 1;
    player.health = 10;
    player.symbol = '@';

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].health = 3;
        enemies[i].symbol = 'E';
        enemies[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        enemies[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
    }

    for (int y = 0; y < MAP_HEIGHT; y++)
        for (int x = 0; x < MAP_WIDTH; x++)
            gameMap[y][x] = '#';

    while (roomCount < MAX_ROOMS) {
        Room room;
        room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.pos.x = rand() % (MAP_WIDTH - room.width - 1) + 1;
        room.pos.y = rand() % (MAP_HEIGHT - room.height - 1) + 1;

        int collision = 0;
        for (int i = 0; i < roomCount; i++) {
            if (room.pos.x < rooms[i].pos.x + rooms[i].width &&
                room.pos.x + room.width > rooms[i].pos.x &&
                room.pos.y < rooms[i].pos.y + rooms[i].height &&
                room.pos.y + room.height > rooms[i].pos.y) {
                collision = 1;
                break;
            }
        }

        if (!collision) {
            rooms[roomCount++] = room;
            for (int y = room.pos.y; y < room.pos.y + room.height; y++)
                for (int x = room.pos.x; x < room.pos.x + room.width; x++)
                    gameMap[y][x] = '.';
        }
    }
}

void drawMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (y == player.pos.y && x == player.pos.x)
                printf("%c", player.symbol);
            else {
                int isEnemy = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (enemies[i].pos.x == x && enemies[i].pos.y == y && enemies[i].health > 0) {
                        printf("%c", enemies[i].symbol);
                        isEnemy = 1;
                        break;
                    }
                }
                if (!isEnemy)
                    printf("%c", gameMap[y][x]);
            }
        }
        printf("\n");
    }
}

void update() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].health > 0) {
            int moveX = (rand() % 3) - 1; // -1, 0, or 1
            int moveY = (rand() % 3) - 1; // -1, 0, or 1
            enemies[i].pos.x += moveX;
            enemies[i].pos.y += moveY;

            // Keep enemies inside the borders
            if (enemies[i].pos.x < 1) enemies[i].pos.x = 1;
            if (enemies[i].pos.x >= MAP_WIDTH - 1) enemies[i].pos.x = MAP_WIDTH - 2;
            if (enemies[i].pos.y < 1) enemies[i].pos.y = 1;
            if (enemies[i].pos.y >= MAP_HEIGHT - 1) enemies[i].pos.y = MAP_HEIGHT - 2;
        }
    }
}

void playerMove(int dx, int dy) {
    int newX = player.pos.x + dx;
    int newY = player.pos.y + dy;

    if (newX > 0 && newX < MAP_WIDTH - 1 && newY > 0 && newY < MAP_HEIGHT - 1 && gameMap[newY][newX] == '.') {
        player.pos.x = newX;
        player.pos.y = newY;
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].pos.x == player.pos.x && enemies[i].pos.y == player.pos.y) {
            player.health--;
            printf("You've been hit! Health: %d\n", player.health);
            if (player.health <= 0) {
                printf("Game Over!\n");
                exit(0);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGame();

    while (1) {
        system("clear");
        drawMap();
        printf("Player Health: %d\n", player.health);
        printf("Use WASD to move. 'q' to quit.\n");

        char input = getchar();
        switch (input) {
            case 'w': playerMove(0, -1); break;
            case 'a': playerMove(-1, 0); break;
            case 's': playerMove(0, 1); break;
            case 'd': playerMove(1, 0); break;
            case 'q': return 0;
        }
        update();
        usleep(200000); // Sleep for 200ms
    }

    return 0;
}