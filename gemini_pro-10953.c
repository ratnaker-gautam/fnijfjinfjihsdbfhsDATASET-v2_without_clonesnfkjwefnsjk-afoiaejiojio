//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH  80
#define MAP_HEIGHT 25

typedef struct {
    int x, y;
    char symbol;
    char color;
} Entity;

typedef struct {
    char symbol;
    char color;
} Tile;

typedef struct {
    Tile tiles[MAP_HEIGHT][MAP_WIDTH];
    Entity entities[100];
    int num_entities;
} World;

World world;

void init_world() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            world.tiles[y][x].symbol = '.';
            world.tiles[y][x].color = 'g';
        }
    }
}

void generate_map() {
    // Generate a random number of rooms
    int num_rooms = rand() % 10 + 5;

    // Generate each room
    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % (MAP_WIDTH - 10) + 5;
        int y = rand() % (MAP_HEIGHT - 10) + 5;
        int width = rand() % 10 + 5;
        int height = rand() % 10 + 5;

        for (int j = y; j < y + height; j++) {
            for (int k = x; k < x + width; k++) {
                world.tiles[j][k].symbol = ' ';
                world.tiles[j][k].color = 'w';
            }
        }
    }

    // Connect the rooms with corridors
    for (int i = 0; i < num_rooms; i++) {
        // Get the center of the room
        int x1 = rand() % (MAP_WIDTH - 10) + 5;
        int y1 = rand() % (MAP_HEIGHT - 10) + 5;

        // Get the center of the next room
        int x2 = rand() % (MAP_WIDTH - 10) + 5;
        int y2 = rand() % (MAP_HEIGHT - 10) + 5;

        // Draw a line between the two centers
        for (int j = y1; j < y2; j++) {
            world.tiles[j][x1].symbol = ' ';
            world.tiles[j][x1].color = 'w';
        }
        for (int k = x1; k < x2; k++) {
            world.tiles[y2][k].symbol = ' ';
            world.tiles[y2][k].color = 'w';
        }
    }
}

void add_entity(int x, int y, char symbol, char color) {
    Entity entity = {x, y, symbol, color};
    world.entities[world.num_entities++] = entity;
}

void render_world() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", world.tiles[y][x].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_world();
    generate_map();
    add_entity(10, 10, '@', 'w');
    render_world();
    return 0;
}