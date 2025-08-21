//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} pos_t;

typedef struct {
    char ch;
    int value;
} cell_t;

void generate_map(cell_t map[][WIDTH], int w, int h) {
    int i, j, r, c;
    pos_t player;

    srand(time(NULL));

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            map[i][j].ch = ' ';
            map[i][j].value = 0;
        }
        map[i][rand() % w].ch = '#';
        map[i][rand() % w].value = 1;
    }

    player.x = rand() % w;
    player.y = rand() % h;
    map[player.y][player.x].ch = '@';
    map[player.y][player.x].value = 2;
}

void print_map(cell_t map[][WIDTH], int w, int h) {
    int i, j;

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            printf("%c", map[i][j].ch);
        }
        printf("\n");
    }
}

int main() {
    cell_t dungeon[HEIGHT][WIDTH];
    int w = WIDTH;
    int h = HEIGHT;

    generate_map(dungeon, w, h);
    print_map(dungeon, w, h);

    return 0;
}