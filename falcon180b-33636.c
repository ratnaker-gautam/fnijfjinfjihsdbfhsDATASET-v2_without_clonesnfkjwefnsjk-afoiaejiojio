//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 12
#define NUM_JUMPERS 2
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'
#define JUMPER 'J'

typedef struct {
    char color;
    int row;
    int col;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];
int num_white_pieces = 0;
int num_black_pieces = 0;
int num_jumpers = 0;

void init_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].color = EMPTY;
        }
    }
}

void place_piece(int row, int col, char color) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        if (board[row][col].color == EMPTY) {
            board[row][col].color = color;
            if (color == WHITE) {
                num_white_pieces++;
            } else {
                num_black_pieces++;
            }
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].color);
        }
        printf("\n");
    }
}

int check_win() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].color == WHITE) {
                if (i == 0 || j == 0 || i == BOARD_SIZE - 1 || j == BOARD_SIZE - 1) {
                    return 1;
                }
            } else if (board[i][j].color == BLACK) {
                if (i == 0 || j == 0 || i == BOARD_SIZE - 1 || j == BOARD_SIZE - 1) {
                    return -1;
                }
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_board();
    int player = rand() % 2;
    while (1) {
        system("clear");
        print_board();
        if (player == 0) {
            printf("White's turn\n");
        } else {
            printf("Black's turn\n");
        }
        int row, col;
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
            if (board[row][col].color == EMPTY) {
                place_piece(row, col, WHITE);
                player = 1;
            } else if (board[row][col].color == BLACK) {
                place_piece(row, col, BLACK);
                player = 0;
            }
        } else {
            printf("Invalid move\n");
        }
        int result = check_win();
        if (result!= 0) {
            printf("Player %d wins!\n", result);
            break;
        }
    }
    return 0;
}