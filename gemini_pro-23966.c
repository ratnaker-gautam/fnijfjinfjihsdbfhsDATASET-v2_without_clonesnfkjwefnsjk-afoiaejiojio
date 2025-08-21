//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char symbol;
    int color;
} Tile;

typedef struct {
    Position position;
    int health;
    int attack;
    int defense;
} Entity;

Tile map[MAP_WIDTH][MAP_HEIGHT];
Entity entities[10];

void generateMap() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j].symbol = '.';
            map[i][j].color = 0;
        }
    }

    // Create some walls
    for (int i = 0; i < MAP_WIDTH; i++) {
        map[i][0].symbol = '#';
        map[i][MAP_HEIGHT - 1].symbol = '#';
    }
    for (int i = 0; i < MAP_HEIGHT; i++) {
        map[0][i].symbol = '#';
        map[MAP_WIDTH - 1][i].symbol = '#';
    }

    // Create some rooms
    for (int i = 0; i < 10; i++) {
        int x = rand() % (MAP_WIDTH - 10) + 5;
        int y = rand() % (MAP_HEIGHT - 10) + 5;
        int width = rand() % 6 + 5;
        int height = rand() % 6 + 5;

        for (int j = 0; j < width; j++) {
            for (int k = 0; k < height; k++) {
                map[x + j][y + k].symbol = '.';
            }
        }
    }
}

void placeEntities() {
    // Place the player
    entities[0].position.x = MAP_WIDTH / 2;
    entities[0].position.y = MAP_HEIGHT / 2;
    entities[0].health = 100;
    entities[0].attack = 10;
    entities[0].defense = 5;

    // Place some enemies
    for (int i = 1; i < 10; i++) {
        entities[i].position.x = rand() % MAP_WIDTH;
        entities[i].position.y = rand() % MAP_HEIGHT;
        entities[i].health = 100;
        entities[i].attack = 10;
        entities[i].defense = 5;
    }
}

void printMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[j][i].symbol);
        }
        printf("\n");
    }
}

void printEntities() {
    for (int i = 0; i < 10; i++) {
        printf("Entity %d: (%d, %d)\n", i, entities[i].position.x, entities[i].position.y);
    }
}

int main() {
    srand(time(NULL));
    generateMap();
    placeEntities();
    printMap();
    printEntities();
    return 0;
}