//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 40
#define MAP_WIDTH 40
#define MAP_HEIGHT 20
#define NUM_MONSTERS 5
#define NUM_ITEMS 10

typedef struct {
    int x, y;
} Vector2D;

typedef struct {
    char symbol;
    bool is_wall;
} Tile;

typedef struct {
    Vector2D position;
    int health;
} Monster;

typedef struct {
    Vector2D position;
    char symbol;
} Item;

Tile map[MAP_HEIGHT][MAP_WIDTH];
Monster monsters[NUM_MONSTERS];
Item items[NUM_ITEMS];

void generate_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j].symbol = rand() % 2? '#' : '.';
            map[i][j].is_wall = map[i][j].symbol == '#';
        }
    }
}

void generate_monsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].position.x = rand() % MAP_WIDTH;
        monsters[i].position.y = rand() % MAP_HEIGHT;
        monsters[i].health = rand() % 10 + 1;
    }
}

void generate_items() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].position.x = rand() % MAP_WIDTH;
        items[i].position.y = rand() % MAP_HEIGHT;
        items[i].symbol = rand() % 2? '!' : '*';
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    generate_monsters();
    generate_items();

    while (true) {
        system("clear");
        print_map();

        for (int i = 0; i < NUM_MONSTERS; i++) {
            printf("Monster %d: Health: %d\n", i + 1, monsters[i].health);
        }

        for (int i = 0; i < NUM_ITEMS; i++) {
            printf("Item %d: %c\n", i + 1, items[i].symbol);
        }

        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}