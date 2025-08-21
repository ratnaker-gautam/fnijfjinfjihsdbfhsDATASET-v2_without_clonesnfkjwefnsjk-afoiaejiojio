//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25
#define BOARD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Cell;

void init_board(Cell *board) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].x = rand() % WIDTH;
        board[i].y = rand() % HEIGHT;
    }
}

void print_board(Cell *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("(%d, %d) ", board[i].x, board[i].y);
    }
    printf("\n");
}

int count_neighbors(Cell *board, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && ny >= 0 && nx < WIDTH && ny < HEIGHT) {
                count += board[nx * HEIGHT + ny].x;
            }
        }
    }
    return count;
}

void next_generation(Cell *board) {
    Cell new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int x = board[i].x;
        int y = board[i].y;
        int count = count_neighbors(board, x, y);
        if (count == 3) {
            new_board[i].x = 1;
        } else if (count == 2) {
            new_board[i].x = 0;
        } else {
            new_board[i].x = -1;
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    Cell board[BOARD_SIZE];
    init_board(board);
    printf("Initial board:\n");
    print_board(board);
    for (int i = 0; i < 10; i++) {
        next_generation(board);
        printf("Generation %d:\n", i + 1);
        print_board(board);
    }
    return 0;
}