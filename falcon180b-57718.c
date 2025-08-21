//Falcon-180B DATASET v1.0 Category: Table Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define BOARD_SIZE (HEIGHT * WIDTH)

enum cell_type {
    EMPTY = 0,
    PLAYER_1 = 1,
    PLAYER_2 = 2
};

typedef struct {
    enum cell_type cell_type;
    int x, y;
} cell_t;

cell_t board[BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].cell_type = EMPTY;
        board[i].x = -1;
        board[i].y = -1;
    }
}

void draw_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i].cell_type == EMPTY) {
            printf(" ");
        } else if (board[i].cell_type == PLAYER_1) {
            printf("X");
        } else {
            printf("O");
        }
    }
    printf("\n");
}

int check_winner() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i].cell_type == EMPTY) {
            continue;
        }
        if (board[i].x == -1 && board[i].y == -1) {
            board[i].x = rand() % HEIGHT;
            board[i].y = rand() % WIDTH;
        }
        if (board[i].x == board[i].y) {
            return board[i].cell_type;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_board();
    printf("Welcome to Shape Shifting Tic Tac Toe!\n\n");
    draw_board();
    int player = 1;
    int moves = 0;
    while (moves < BOARD_SIZE) {
        int x, y;
        printf("Player %d's turn. Enter your move (row, col): ", player);
        scanf("%d %d", &x, &y);
        if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
            printf("Invalid move.\n");
            continue;
        }
        if (board[y * HEIGHT + x].cell_type!= EMPTY) {
            printf("Cell already occupied.\n");
            continue;
        }
        board[y * HEIGHT + x].cell_type = (player == 1)? PLAYER_1 : PLAYER_2;
        board[y * HEIGHT + x].x = x;
        board[y * HEIGHT + x].y = y;
        moves++;
        if (check_winner()!= 0) {
            printf("Player %d wins!\n", check_winner());
            break;
        }
        player = (player == 1)? 2 : 1;
    }
    if (moves == BOARD_SIZE) {
        printf("It's a draw.\n");
    }
    return 0;
}