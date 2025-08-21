//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define WALL 1
#define PATH 0
#define HERO 2
#define TREASURE 3

int map[WIDTH][HEIGHT];
int hero_x = 1, hero_y = 1;

void generate_maze(int x, int y, int w, int h) {
    if (w > 1 && h > 1) {
        map[x][y] = PATH;

        int r1 = rand() % 2;
        int r2 = rand() % 2;

        if (r1) {
            generate_maze(x + 2, y, w - 2, h);
        } else if (r2 && x > 1) {
            generate_maze(x - 2, y, w, h);
        } else if (!r1 && y > 1) {
            generate_maze(x, y - 2, w, h);
        } else if (!r2 && y < h - 1) {
            generate_maze(x, y + 2, w, h);
        }
    } else if (w == 1 && h > 1) {
        map[x][y] = PATH;
        if (y > 1) {
            map[x][y - 1] = WALL;
            generate_maze(x, y - 2, w, h);
        } else {
            map[x][y + 1] = WALL;
            generate_maze(x, y + 2, w, h);
        }
    } else if (w > 1 && h == 1) {
        map[x][y] = PATH;
        if (x > 1) {
            map[x - 1][y] = WALL;
            generate_maze(x - 2, y, w, h);
        } else {
            map[x + 1][y] = WALL;
            generate_maze(x + 2, y, w, h);
        }
    }
}

void print_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[x][y] == WALL ? '#' : map[x][y] == PATH ? ' ' : map[x][y] == HERO ? '@' : map[x][y] == TREASURE ? 'T' : '.');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    map[0][0] = WALL;
    map[WIDTH - 1][HEIGHT - 1] = WALL;

    generate_maze(1, 1, WIDTH - 2, HEIGHT - 2);

    map[hero_x][hero_y] = HERO;

    int x = rand() % (WIDTH - 2) + 1;
    int y = rand() % (HEIGHT - 2) + 1;
    map[x][y] = TREASURE;

    print_map();

    getchar();

    return 0;
}