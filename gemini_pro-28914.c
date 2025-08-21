//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Structure to represent a single cell on the map
typedef struct Cell {
    char symbol;
    int is_wall;
    int is_visible;
} Cell;

// Structure to represent the entire map
typedef struct Map {
    Cell cells[MAP_HEIGHT][MAP_WIDTH];
} Map;

// Function to initialize the map with walls
void init_map(Map *map) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map->cells[i][j].symbol = '#';
            map->cells[i][j].is_wall = 1;
            map->cells[i][j].is_visible = 0;
        }
    }
}

// Function to generate a random map
void generate_map(Map *map) {
    srand(time(NULL));

    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (rand() % 2 == 0) {
                map->cells[i][j].is_wall = 0;
                map->cells[i][j].symbol = '.';
            }
        }
    }
}

// Function to print the map
void print_map(Map *map) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map->cells[i][j].symbol);
        }
        printf("\n");
    }
}

// Main function
int main() {
    Map map;

    init_map(&map);
    generate_map(&map);
    print_map(&map);

    return 0;
}