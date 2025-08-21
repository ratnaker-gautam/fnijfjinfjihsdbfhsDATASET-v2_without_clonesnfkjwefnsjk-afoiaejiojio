//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_MONSTERS 10
#define MAX_ITEMS 10

typedef struct {
    int x, y;
    char symbol;
} tile;

typedef struct {
    int x, y;
    char symbol;
    int health;
} monster;

typedef struct {
    int x, y;
    char symbol;
    int value;
} item;

tile map[HEIGHT][WIDTH];
monster monsters[MAX_MONSTERS];
item items[MAX_ITEMS];

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j].symbol = '.';
            map[i][j].x = i;
            map[i][j].y = j;
        }
    }
}

void init_monsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        monsters[i].symbol = 'M';
        monsters[i].x = rand() % HEIGHT;
        monsters[i].y = rand() % WIDTH;
        monsters[i].health = rand() % 10 + 1;
    }
}

void init_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].symbol = '$';
        items[i].x = rand() % HEIGHT;
        items[i].y = rand() % WIDTH;
        items[i].value = rand() % 10 + 1;
    }
}

void generate_map() {
    srand(time(0));
    init_map();
    init_monsters();
    init_items();
}

void draw_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    generate_map();
    draw_map();
    return 0;
}