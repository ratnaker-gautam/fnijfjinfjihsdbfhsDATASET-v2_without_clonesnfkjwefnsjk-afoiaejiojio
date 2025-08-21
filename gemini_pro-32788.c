//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int world[HEIGHT][WIDTH];

void init_world() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            world[i][j] = 0;
        }
    }
}

void set_cell(int x, int y) {
    world[y][x] = 1;
}

void print_world() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", world[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && world[ny][nx]) count++;
        }
    }
    return count;
}

void update_world() {
    int new_world[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int n = count_neighbors(j, i);
            if (world[i][j]) {
                new_world[i][j] = (n == 2 || n == 3);
            } else {
                new_world[i][j] = (n == 3);
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            world[i][j] = new_world[i][j];
        }
    }
}

int main() {
    init_world();
    set_cell(40, 10);
    set_cell(41, 10);
    set_cell(42, 10);
    print_world();
    while (1) {
        update_world();
        print_world();
        getchar();
    }
    return 0;
}