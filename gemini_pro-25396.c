//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

char map[MAP_HEIGHT][MAP_WIDTH];

struct player {
    int x, y;
    int hp;
};

struct monster {
    int x, y;
    int hp;
};

void generate_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '.';
        }
    }

    // Generate walls
    for (int i = 0; i < MAP_HEIGHT; i++) {
        map[i][0] = '#';
        map[i][MAP_WIDTH - 1] = '#';
    }
    for (int i = 0; i < MAP_WIDTH; i++) {
        map[0][i] = '#';
        map[MAP_HEIGHT - 1][i] = '#';
    }

    // Generate rooms
    int num_rooms = 10;
    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % (MAP_WIDTH - 4) + 2;
        int y = rand() % (MAP_HEIGHT - 4) + 2;
        int width = rand() % 4 + 4;
        int height = rand() % 4 + 4;

        for (int j = x; j < x + width; j++) {
            for (int k = y; k < y + height; k++) {
                map[k][j] = '.';
            }
        }
    }

    // Generate corridors
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (map[i][j] == '.') {
                int num_neighbors = 0;
                if (map[i - 1][j] == '.') num_neighbors++;
                if (map[i + 1][j] == '.') num_neighbors++;
                if (map[i][j - 1] == '.') num_neighbors++;
                if (map[i][j + 1] == '.') num_neighbors++;

                if (num_neighbors > 1) {
                    map[i][j] = '#';
                }
            }
        }
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    print_map();

    return 0;
}