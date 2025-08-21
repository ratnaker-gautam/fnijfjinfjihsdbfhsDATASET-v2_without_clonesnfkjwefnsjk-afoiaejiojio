//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH  21
#define HEIGHT 11
#define BOARD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

Point neighbors[8] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1},      {0, 1},
    {1, -1}, {1, 0}, {1, 1}
};

int board[HEIGHT][WIDTH];

void print_board(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

void set_cell(int x, int y) {
    board[y][x] = 1;
}

int count_neighbors(int x, int y) {
    int i, count = 0;

    for (i = 0; i < 8; i++) {
        if (x + neighbors[i].x >= 0 && x + neighbors[i].x < WIDTH &&
            y + neighbors[i].y >= 0 && y + neighbors[i].y < HEIGHT &&
            board[y + neighbors[i].y][x + neighbors[i].x]) {
            count++;
        }
    }

    return count;
}

void update_board(void) {
    int i, j, new_board[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            new_board[i][j] = board[i][j];
            int neighbors_count = count_neighbors(j, i);

            switch (board[i][j]) {
                case 1:
                    if (neighbors_count < 2 || neighbors_count > 3) {
                        new_board[i][j] = 0;
                    }
                    break;
                case 0:
                    if (neighbors_count == 3) {
                        new_board[i][j] = 1;
                    }
                    break;
            }
        }
    }

    memcpy(board, new_board, BOARD_SIZE * sizeof(int));
}

int main() {
    srand(time(NULL));

    // Initialize the board with some random cells
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (rand() % 2) {
                set_cell(j, i);
            }
        }
    }

    int step = 0;
    while (1) {
        printf("Generation %d:\n", step++);
        print_board();
        update_board();
        system("clear"); // Unix-based systems
        //system("cls"); // Windows
    }

    return 0;
}