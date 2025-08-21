//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 20
#define WIDTH 40
#define BOARD_SIZE (HEIGHT * WIDTH)
#define NUM_PIECES (BOARD_SIZE * BOARD_SIZE / 4)

enum color {
    WHITE,
    BLACK
};

enum piece {
    EMPTY = 0,
    X,
    O
};

void print_board(char board[HEIGHT][WIDTH], enum color color) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH];
    enum color current_color = WHITE;
    int num_moves = 0;

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = EMPTY;
        }
    }

    while (num_moves < NUM_PIECES) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (board[x][y]!= EMPTY);

        board[x][y] = (current_color == WHITE)? X : O;
        current_color = (current_color == WHITE)? BLACK : WHITE;
        ++num_moves;
    }

    print_board(board, WHITE);

    return 0;
}