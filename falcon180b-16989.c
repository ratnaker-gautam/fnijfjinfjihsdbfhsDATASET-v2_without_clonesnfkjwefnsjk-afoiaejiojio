//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 10
#define COLS 20
#define MAX_OBJECTS 100
#define MAX_TYPES 10
#define MAX_NAMES 50

typedef struct {
    char name[MAX_NAMES];
    int health;
    int attack;
    int defense;
    int speed;
    int type;
} Object;

typedef struct {
    int x;
    int y;
} Coord;

Object objects[MAX_OBJECTS];
char map[ROWS][COLS];
int playerX, playerY;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        objects[i].health = rand() % 100 + 1;
        objects[i].attack = rand() % 100 + 1;
        objects[i].defense = rand() % 100 + 1;
        objects[i].speed = rand() % 100 + 1;
        objects[i].type = rand() % MAX_TYPES + 1;
    }
    memset(map, '#', ROWS * COLS);
    playerX = 0;
    playerY = 0;
}

void drawMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == '#') {
                printf("#");
            } else if (map[i][j] == '@') {
                printf("@");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    while (1) {
        drawMap();
        printf("Health: %d\n", objects[0].health);
        printf("Attack: %d\n", objects[0].attack);
        printf("Defense: %d\n", objects[0].defense);
        printf("Speed: %d\n", objects[0].speed);
        printf("Type: %d\n", objects[0].type);
        getchar();
    }
    return 0;
}