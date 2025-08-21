//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 10
#define DEPTH 5

typedef struct {
    int x, y, z;
} position_t;

char map[HEIGHT][WIDTH];
position_t player = {13, 7, 0};

void generate_map() {
    int i, j, k;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            map[i][j] = (rand() % 2) ? '.' : '#';
        }
    }

    for (i = 0; i < 10; ++i) {
        k = rand() % (HEIGHT * WIDTH);
        if (map[player.y + (k / WIDTH)][player.x + (k % WIDTH)] != '#') {
            --i;
            continue;
        }
        map[player.y + (k / WIDTH)][player.x + (k % WIDTH)] = 'S';
        player.x = player.x + (k % WIDTH);
        player.y = player.y + (k / WIDTH);
    }
}

void print_map() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    while (1) {
        print_map();
        // TODO: Add game logic here
    }
    return 0;
}