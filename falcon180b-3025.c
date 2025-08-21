//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOMS 100

typedef struct {
    int x, y;
    char c;
    int visited;
} cell;

typedef struct {
    int x, y;
    int w, h;
} rect;

cell map[HEIGHT][WIDTH];
cell player;

void init_map() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j].x = i;
            map[i][j].y = j;
            map[i][j].c = '.';
            map[i][j].visited = 0;
        }
    }
    player.x = 0;
    player.y = 0;
    player.c = '@';
    player.visited = 1;
}

void draw_map() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (map[i][j].visited) {
                printf("%c", map[i][j].c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generate_room(int x, int y, int w, int h) {
    int i, j;
    for (i = x; i < x + w; i++) {
        for (j = y; j < y + h; j++) {
            map[i][j].c = '#';
            map[i][j].visited = 1;
        }
    }
}

void generate_dungeon() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        int x = rand() % (HEIGHT - 4) + 1;
        int y = rand() % (WIDTH - 4) + 1;
        int w = rand() % 6 + 4;
        int h = rand() % 6 + 4;
        generate_room(x, y, w, h);
    }
}

int main() {
    srand(time(NULL));
    init_map();
    generate_dungeon();
    draw_map();
    return 0;
}