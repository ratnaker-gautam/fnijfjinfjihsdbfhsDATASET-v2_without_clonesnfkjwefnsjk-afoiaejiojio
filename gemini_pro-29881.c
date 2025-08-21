//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[WIDTH][HEIGHT];

void init_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[x][y] = '.';
        }
    }
}

void generate_dungeon() {
    // Generate a random starting point
    int sx = rand() % WIDTH;
    int sy = rand() % HEIGHT;

    // Create the dungeon using a recursive backtracker algorithm
    int dx[] = { 1, 0, -1, 0 };
    int dy[] = { 0, 1, 0, -1 };

    for (int i = 0; i < 4; i++) {
        int x = sx + dx[i];
        int y = sy + dy[i];

        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && map[x][y] == '.') {
            map[x][y] = '#';
            generate_dungeon(x, y);
        }
    }
}

void print_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[x][y]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the map
    init_map();

    // Generate the dungeon
    generate_dungeon();

    // Print the map
    print_map();

    return 0;
}