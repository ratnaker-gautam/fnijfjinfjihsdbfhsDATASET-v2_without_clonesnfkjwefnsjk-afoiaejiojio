//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int gen = 0;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 100 < 25) ? '*' : ' ';
        }
    }
}

void print() {
    printf("Generation %d\n", gen++);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH && grid[x + i][y + j] == '*') count++;
        }
    }
    return count;
}

void update() {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = count_neighbors(i, j);
            if (grid[i][j] == '*') {
                new_grid[i][j] = (count == 2 || count == 3) ? '*' : ' ';
            } else {
                new_grid[i][j] = (count == 3) ? '*' : ' ';
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    print();
    while (1) {
        update();
        print();
    }
    return 0;
}