//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];

void generate_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = '.';
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        map[i][0] = '#';
        map[i][WIDTH - 1] = '#';
    }

    for (int i = 0; i < WIDTH; i++) {
        map[0][i] = '#';
        map[HEIGHT - 1][i] = '#';
    }

    for (int i = 0; i < 100; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        map[y][x] = '#';
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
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