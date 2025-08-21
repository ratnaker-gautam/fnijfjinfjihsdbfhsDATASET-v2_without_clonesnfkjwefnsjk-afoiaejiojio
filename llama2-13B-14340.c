//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SQUARE_SIZE 5

typedef struct {
    char color;
    int row;
    int col;
} square_t;

square_t board[WIDTH][HEIGHT];

void init_board() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board[i][j].color = ' ';
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%c ", board[i][j].color);
        }
        printf("\n");
    }
}

void make_move(int row, int col) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board[i][j].color == ' ') {
                board[i][j].color = 'X';
                break;
            }
        }
    }
}

void check_win() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board[i][j].color == 'X') {
                if (board[i][j + 1].color == 'X' && board[i][j - 1].color == 'X' &&
                        board[i + 1][j].color == 'X' && board[i - 1][j].color == 'X') {
                    printf("Checkers wins! \n");
                    return;
                }
            }
        }
    }
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board[i][j].color == 'O') {
                if (board[i][j + 1].color == 'X' && board[i][j - 1].color == 'X' &&
                        board[i + 1][j].color == 'X' && board[i - 1][j].color == 'X') {
                    printf("O wins! \n");
                    return;
                }
            }
        }
    }
    printf("It's a draw. \n");
}

int main() {
    srand(time(NULL));
    init_board();
    char move = 'A';
    int row, col;

    while (1) {
        print_board();
        printf("Enter move (A-H): ");
        scanf("%c", &move);

        row = move - 'A';
        col = move - 'A' % WIDTH;

        make_move(row, col);

        check_win();
    }

    return 0;
}