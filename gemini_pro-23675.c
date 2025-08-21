//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

typedef struct {
    char glyph;
    int color;
} Tile;

Tile map[MAP_WIDTH][MAP_HEIGHT];

void generate_map() {
    // Initialize the map with walls
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            map[x][y].glyph = '#';
            map[x][y].color = 0x7f7f7f;
        }
    }

    // Create some rooms
    for (int i = 0; i < 10; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        int width = rand() % 10 + 5;
        int height = rand() % 10 + 5;

        for (int j = x; j < x + width; j++) {
            for (int k = y; k < y + height; k++) {
                map[j][k].glyph = '.';
                map[j][k].color = 0x000000;
            }
        }
    }

    // Create some corridors
    for (int i = 0; i < 10; i++) {
        int x1 = rand() % MAP_WIDTH;
        int y1 = rand() % MAP_HEIGHT;
        int x2 = rand() % MAP_WIDTH;
        int y2 = rand() % MAP_HEIGHT;

        if (x1 == x2) {
            for (int y = y1; y < y2; y++) {
                map[x1][y].glyph = '.';
                map[x1][y].color = 0x000000;
            }
        } else {
            for (int x = x1; x < x2; x++) {
                map[x][y1].glyph = '.';
                map[x][y1].color = 0x000000;
            }
        }
    }
}

void render_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[x][y].glyph);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    render_map();

    return 0;
}