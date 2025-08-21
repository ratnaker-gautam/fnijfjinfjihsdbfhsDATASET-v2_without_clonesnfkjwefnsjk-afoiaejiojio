//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    char symbol;
    int value;
} Tile;

Tile world[WIDTH][HEIGHT];
Position player = {10, 5};

void generate_world() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            world[i][j].symbol = ' ';
            world[i][j].value = 0;
        }
    }

    for (i = 0; i < 5; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        world[x][y].symbol = '@';
        world[x][y].value = 1;
    }

    for (i = 0; i < WIDTH; i++) {
        world[i][0].symbol = '#';
        world[i][HEIGHT - 1].symbol = '#';
    }

    for (i = 0; i < HEIGHT; i++) {
        world[0][i].symbol = '#';
        world[WIDTH - 1][i].symbol = '#';
    }
}

void print_world() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%c", world[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_world();

    while (1) {
        print_world();
        // Add game logic here
    }

    return 0;
}