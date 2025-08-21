//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define CHAR_COUNT 10

typedef struct {
    int x, y;
} position;

typedef struct {
    char symbol;
    int value;
} tile;

position player = {10, 5};
tile world[HEIGHT][WIDTH];

void generate_world() {
    int i, j, value;
    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            value = rand() % CHAR_COUNT;
            world[i][j] = (tile){'.', value};
        }
    }

    for (i = 0; i < 10; i++) {
        world[rand() % HEIGHT][rand() % WIDTH] = (tile){'X', 10};
    }

    world[player.y][player.x] = (tile) {'@', 0};
}

void print_world() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", world[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    generate_world();

    while (1) {
        print_world();
        // Add game logic here
    }

    return 0;
}