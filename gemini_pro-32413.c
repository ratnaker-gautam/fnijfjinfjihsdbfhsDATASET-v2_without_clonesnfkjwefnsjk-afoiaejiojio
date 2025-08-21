//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    char symbol;
    int hp;
    int atk;
    int def;
} Entity;

typedef struct {
    char symbol;
    int hardness;
    int walkable;
} Tile;

Tile map[WIDTH][HEIGHT];
Entity player, enemies[10];

void generateMap() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
                map[i][j].symbol = '#';
                map[i][j].hardness = 100;
                map[i][j].walkable = 0;
            } else {
                map[i][j].symbol = '.';
                map[i][j].hardness = 0;
                map[i][j].walkable = 1;
            }
        }
    }
}

void placePlayer() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.symbol = '@';
    player.hp = 100;
    player.atk = 10;
    player.def = 5;
}

void placeEnemies() {
    for (int i = 0; i < 10; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].symbol = 'E';
        enemies[i].hp = 50;
        enemies[i].atk = 5;
        enemies[i].def = 2;
    }
}

void drawMap() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == player.x && j == player.y) {
                printf("%c", player.symbol);
            } else {
                printf("%c", map[i][j].symbol);
            }
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    if (map[player.x + dx][player.y + dy].walkable) {
        player.x += dx;
        player.y += dy;
    }
}

void attack(Entity* attacker, Entity* defender) {
    int damage = attacker->atk - defender->def;
    if (damage > 0) {
        defender->hp -= damage;
    }
}

void updateEnemies() {
    for (int i = 0; i < 10; i++) {
        int dx = player.x - enemies[i].x;
        int dy = player.y - enemies[i].y;
        if (abs(dx) + abs(dy) <= 1) {
            attack(&enemies[i], &player);
        } else {
            if (dx > 0) {
                movePlayer(-1, 0);
            } else if (dx < 0) {
                movePlayer(1, 0);
            } else if (dy > 0) {
                movePlayer(0, -1);
            } else if (dy < 0) {
                movePlayer(0, 1);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generateMap();
    placePlayer();
    placeEnemies();
    while (player.hp > 0) {
        drawMap();
        char input;
        scanf(" %c", &input);
        switch (input) {
            case 'w':
                movePlayer(0, -1);
                break;
            case 'a':
                movePlayer(-1, 0);
                break;
            case 's':
                movePlayer(0, 1);
                break;
            case 'd':
                movePlayer(1, 0);
                break;
        }
        updateEnemies();
    }
    printf("You died!\n");
    return 0;
}