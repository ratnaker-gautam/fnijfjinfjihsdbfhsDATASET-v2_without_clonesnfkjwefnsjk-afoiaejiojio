//Falcon-180B DATASET v1.0 Category: Pac-Man Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 24
#define MAP_HEIGHT 18
#define WALL_CHAR '#'
#define PATH_CHAR '.'
#define PILL_CHAR 'o'
#define PACMAN_CHAR 'P'
#define GHOST_CHAR 'G'
#define GHOST_EYE_CHAR 'e'

typedef struct {
    int x, y;
} Point;

void initMap(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = WALL_CHAR;
        }
    }

    // Set up the pill locations
    int pillCount = 0;
    while (pillCount < 20) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        if (map[y][x] == PATH_CHAR) {
            map[y][x] = PILL_CHAR;
            pillCount++;
        }
    }

    // Set up the starting positions for Pacman and ghosts
    map[3][3] = PACMAN_CHAR;
    map[10][10] = GHOST_CHAR;
    map[12][10] = GHOST_CHAR;
    map[14][10] = GHOST_CHAR;
    map[16][10] = GHOST_CHAR;
}

void printMap(const char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char map[MAP_HEIGHT][MAP_WIDTH];
    initMap(map);

    while (1) {
        system("clear");
        printMap(map);
        getchar();
    }

    return 0;
}