//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_MONSTERS 10
#define MAX_ITEMS 20

typedef struct {
    int x, y;
} Vector;

typedef struct {
    char symbol;
    int color;
} Tile;

typedef struct {
    Vector position;
    int health;
    int attack;
} Monster;

typedef struct {
    Vector position;
    char symbol;
    int color;
} Item;

void generate_map(Tile map[HEIGHT][WIDTH]);
void generate_monsters(Monster monsters[MAX_MONSTERS], int count);
void generate_items(Item items[MAX_ITEMS], int count);

int main() {
    srand(time(NULL));

    Tile map[HEIGHT][WIDTH];
    generate_map(map);

    Monster monsters[MAX_MONSTERS];
    generate_monsters(monsters, rand() % MAX_MONSTERS + 1);

    Item items[MAX_ITEMS];
    generate_items(items, rand() % MAX_ITEMS + 1);

    return 0;
}

void generate_map(Tile map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x].symbol = rand() % 2? '#' : '.';
            map[y][x].color = rand() % 8;
        }
    }
}

void generate_monsters(Monster monsters[MAX_MONSTERS], int count) {
    for (int i = 0; i < count; i++) {
        monsters[i].position.x = rand() % WIDTH;
        monsters[i].position.y = rand() % HEIGHT;
        monsters[i].health = rand() % 10 + 1;
        monsters[i].attack = rand() % 10 + 1;
    }
}

void generate_items(Item items[MAX_ITEMS], int count) {
    for (int i = 0; i < count; i++) {
        items[i].position.x = rand() % WIDTH;
        items[i].position.y = rand() % HEIGHT;
        items[i].symbol = rand() % 2? '$' : '*';
        items[i].color = rand() % 8;
    }
}