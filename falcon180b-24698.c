//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOMS 100
#define MAX_MONSTERS 100
#define MAX_ITEMS 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

typedef struct {
    int x, y;
    Tile tile;
} Cell;

typedef struct {
    int x, y;
    int health;
    int attack;
    Tile tile;
} Monster;

typedef struct {
    int x, y;
    char name[32];
    Tile tile;
} Item;

Cell map[HEIGHT][WIDTH];
Monster monsters[MAX_MONSTERS];
Item items[MAX_ITEMS];

void initMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j].x = i;
            map[i][j].y = j;
            map[i][j].tile.symbol = '.';
            map[i][j].tile.color = 7;
        }
    }
}

void initMonsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        monsters[i].x = rand() % HEIGHT;
        monsters[i].y = rand() % WIDTH;
        monsters[i].health = rand() % 10 + 1;
        monsters[i].attack = rand() % 10 + 1;
        monsters[i].tile.symbol = 'M';
        monsters[i].tile.color = 4;
    }
}

void initItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].x = rand() % HEIGHT;
        items[i].y = rand() % WIDTH;
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].tile.symbol = 'I';
        items[i].tile.color = 6;
    }
}

void drawMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].tile.symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initMap();
    initMonsters();
    initItems();

    while (1) {
        drawMap();
        getchar();
    }

    return 0;
}