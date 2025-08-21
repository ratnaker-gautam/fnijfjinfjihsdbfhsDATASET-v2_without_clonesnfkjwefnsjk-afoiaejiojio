//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define PLAYER_SYMBOL '@'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int health;
} Player;

typedef struct {
    Position position;
    int damage;
} Enemy;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Enemy enemies[10];
int enemyCount = 0;

void initMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = ' ';
        }
    }
}

void drawMap() {
    system("clear");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void updatePlayerPosition(int dx, int dy) {
    player.position.x += dx;
    player.position.y += dy;

    if (player.position.x < 0) {
        player.position.x = 0;
    } else if (player.position.x >= MAP_WIDTH) {
        player.position.x = MAP_WIDTH - 1;
    }

    if (player.position.y < 0) {
        player.position.y = 0;
    } else if (player.position.y >= MAP_HEIGHT) {
        player.position.y = MAP_HEIGHT - 1;
    }
}

void spawnEnemy() {
    if (enemyCount >= 10) {
        return;
    }

    srand(time(NULL));
    int x = rand() % MAP_WIDTH;
    int y = rand() % MAP_HEIGHT;

    while (map[y][x] != ' ') {
        x = rand() % MAP_WIDTH;
        y = rand() % MAP_HEIGHT;
    }

    enemies[enemyCount].position.x = x;
    enemies[enemyCount].position.y = y;
    enemies[enemyCount].damage = 1;

    map[y][x] = 'E';

    enemyCount++;
}

void updateEnemies() {
    for (int i = 0; i < enemyCount; i++) {
        int dx = player.position.x - enemies[i].position.x;
        int dy = player.position.y - enemies[i].position.y;

        if (dx != 0 || dy != 0) {
            if (abs(dx) > abs(dy)) {
                if (dx > 0) {
                    enemies[i].position.x++;
                } else {
                    enemies[i].position.x--;
                }
            } else {
                if (dy > 0) {
                    enemies[i].position.y++;
                } else {
                    enemies[i].position.y--;
                }
            }
        }

        if (enemies[i].position.x == player.position.x && enemies[i].position.y == player.position.y) {
            player.health--;
            map[enemies[i].position.y][enemies[i].position.x] = ' ';
            enemies[i].position.x = -1;
            enemies[i].position.y = -1;
        }
    }
}

void drawPlayer() {
    map[player.position.y][player.position.x] = PLAYER_SYMBOL;
}

void drawEnemies() {
    for (int i = 0; i < enemyCount; i++) {
        map[enemies[i].position.y][enemies[i].position.x] = 'E';
    }
}

int main() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    initMap();
    player.position.x = MAP_WIDTH / 2;
    player.position.y = MAP_HEIGHT / 2;
    player.health = 100;

    while (player.health > 0) {
        drawMap();

        int ch = getchar();
        switch (ch) {
            case 'w':
                updatePlayerPosition(0, -1);
                break;
            case 's':
                updatePlayerPosition(0, 1);
                break;
            case 'a':
                updatePlayerPosition(-1, 0);
                break;
            case 'd':
                updatePlayerPosition(1, 0);
                break;
            case 'f':
                spawnEnemy();
                break;
        }

        updateEnemies();

        drawPlayer();
        drawEnemies();
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return 0;
}