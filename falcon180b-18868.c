//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// Define the different types of tiles
#define WALL '#'
#define FLOOR '.'
#define DOOR '+'
#define ENEMY 'E'
#define PLAYER '@'

typedef struct {
    int x;
    int y;
} Point;

void generate_map(char map[HEIGHT][WIDTH]) {
    // Initialize the map with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = WALL;
        }
    }

    // Place the player at the top-left corner
    map[0][0] = PLAYER;

    // Place a door at the bottom-right corner
    map[HEIGHT - 1][WIDTH - 1] = DOOR;

    // Place some enemies randomly
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Point p;
        p.x = rand() % HEIGHT;
        p.y = rand() % WIDTH;
        while (map[p.x][p.y]!= FLOOR) {
            p.x = rand() % HEIGHT;
            p.y = rand() % WIDTH;
        }
        map[p.x][p.y] = ENEMY;
    }
}

void print_map(const char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}