//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_COUNT 32

typedef struct {
    int x;
    int y;
    char color;
    char piece;
} piece_t;

typedef struct {
    piece_t pieces[BOARD_SIZE][BOARD_SIZE];
    int moves[BOARD_SIZE][BOARD_SIZE][BOARD_SIZE][BOARD_SIZE];
    int next_move;
    int current_player;
} board_t;

void print_board(board_t* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->pieces[i][j].color == 'b') {
                printf("[");
            } else if (board->pieces[i][j].color == 'w') {
                printf("]");
            }
            printf("%c%c", 'a' + j, 'a' + i);
        }
        printf("\n");
    }
}

void make_move(board_t* board, int x, int y, char color) {
    board->pieces[x][y].color = color;
    board->pieces[x][y].piece = 'K';
    board->next_move = (x * BOARD_SIZE + y) * 10 + color;
    board->current_player = -board->current_player;
}

int main() {
    srand(time(NULL));

    board_t board;
    board.pieces[0][0].color = 'b';
    board.pieces[0][0].piece = 'R';

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.pieces[i][j].color = 'w';
            board.pieces[i][j].piece = 'P';
        }
    }

    print_board(&board);

    int move = rand() % BOARD_SIZE * BOARD_SIZE + rand() % BOARD_SIZE;
    while (move == board.next_move) {
        move = rand() % BOARD_SIZE * BOARD_SIZE + rand() % BOARD_SIZE;
    }

    make_move(&board, move / BOARD_SIZE, move % BOARD_SIZE, board.current_player == 'w'? 'b' : 'w');

    print_board(&board);

    return 0;
}