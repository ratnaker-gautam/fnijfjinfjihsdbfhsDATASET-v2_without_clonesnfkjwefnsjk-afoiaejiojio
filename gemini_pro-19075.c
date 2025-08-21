//GEMINI-pro DATASET v1.0 Category: Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

struct grid_cell {
    char c;
    int age;
};

struct grid_cell grid[WIDTH][HEIGHT];

void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].c = '.';
            grid[i][j].age = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[j][i].c);
        }
        printf("\n");
    }
}

void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].c == '.') {
                if (rand() % 100 < 10) {
                    grid[i][j].c = '*';
                    grid[i][j].age = 0;
                }
            } else if (grid[i][j].c == '*') {
                grid[i][j].age++;
                if (grid[i][j].age > 10) {
                    grid[i][j].c = '.';
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    while (1) {
        print_grid();
        update_grid();
        usleep(100000);
    }

    return 0;
}