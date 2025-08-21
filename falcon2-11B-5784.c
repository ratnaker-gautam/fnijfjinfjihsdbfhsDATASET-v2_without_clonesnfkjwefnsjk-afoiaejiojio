//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 60
#define MAX_GENERATIONS 1000

typedef struct {
    int alive;
    int x;
    int y;
} Cell;

Cell board[WIDTH * HEIGHT];

void initialize_board(void) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        board[i].x = i % WIDTH;
        board[i].y = i / WIDTH;
        board[i].alive = rand() % 2;
    }
}

void print_board(void) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%s", board[y * WIDTH + x].alive? " |" : " - ");
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    initialize_board();

    int generations = 0;
    while (generations < MAX_GENERATIONS) {
        print_board();

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                int neighbors = 0;
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int neighbor_x = x + dx;
                        int neighbor_y = y + dy;
                        if (neighbor_x >= 0 && neighbor_x < WIDTH && neighbor_y >= 0 && neighbor_y < HEIGHT) {
                            if (board[neighbor_y * WIDTH + neighbor_x].alive) {
                                neighbors++;
                            }
                        }
                    }
                }

                if (board[y * WIDTH + x].alive) {
                    if (neighbors == 2 || neighbors == 3) {
                        board[y * WIDTH + x].alive = 1;
                    } else {
                        board[y * WIDTH + x].alive = 0;
                    }
                } else {
                    if (neighbors == 3) {
                        board[y * WIDTH + x].alive = 1;
                    }
                }
            }
        }

        generations++;
    }

    return 0;
}