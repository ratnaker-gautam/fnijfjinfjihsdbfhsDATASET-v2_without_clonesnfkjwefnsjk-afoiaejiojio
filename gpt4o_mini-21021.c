//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_MONSTERS 10

typedef struct {
    int x;
    int y;
    char symbol;
} Player;

typedef struct {
    int x;
    int y;
    char symbol;
} Monster;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Monster monsters[MAX_MONSTERS];
int monsterCount = 0;

void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            map[y][x] = '.';
        }
    }
}

void placePlayer() {
    player.x = MAP_WIDTH / 2;
    player.y = MAP_HEIGHT / 2;
    map[player.y][player.x] = '@';
}

void placeMonsters() {
    srand(time(NULL));
    while (monsterCount < MAX_MONSTERS) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        if (map[y][x] == '.') {
            monsters[monsterCount].x = x;
            monsters[monsterCount].y = y;
            monsters[monsterCount].symbol = 'M';
            map[y][x] = 'M';
            monsterCount++;
        }
    }
}

void drawMap() {
    system("clear");
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT
        && map[newY][newX] != 'M') {
        map[player.y][player.x] = '.';
        player.x = newX;
        player.y = newY;
        map[player.y][player.x] = '@';
    }
}

void updateMonsters() {
    for (int i = 0; i < monsterCount; ++i) {
        if (rand() % 100 < 50) { // 50% chance to move
            int dx = (rand() % 3) - 1; // -1, 0, or 1
            int dy = (rand() % 3) - 1;
            int newX = monsters[i].x + dx;
            int newY = monsters[i].y + dy;
            if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT
                && map[newY][newX] == '.') {
                map[monsters[i].y][monsters[i].x] = '.';
                monsters[i].x = newX;
                monsters[i].y = newY;
                map[monsters[i].y][monsters[i].x] = 'M';
            }
        }
    }
}

void gameLoop() {
    char input;
    while (1) {
        drawMap();
        printf("Use WASD to move (W=up, A=left, S=down, D=right). Press Q to quit: ");
        scanf(" %c", &input);

        if (input == 'W' || input == 'w') {
            movePlayer(0, -1);
        } else if (input == 'S' || input == 's') {
            movePlayer(0, 1);
        } else if (input == 'A' || input == 'a') {
            movePlayer(-1, 0);
        } else if (input == 'D' || input == 'd') {
            movePlayer(1, 0);
        } else if (input == 'Q' || input == 'q') {
            break;
        }

        updateMonsters();
    }
}

int main() {
    initializeMap();
    placePlayer();
    placeMonsters();
    gameLoop();
    return 0;
}