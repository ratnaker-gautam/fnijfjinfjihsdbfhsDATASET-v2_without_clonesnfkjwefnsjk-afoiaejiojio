//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int value;
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE * BOARD_SIZE];
    int num_pieces;
} Board;

void init_board(Board *board) {
    board->num_pieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->pieces[board->num_pieces].position.x = i;
            board->pieces[board->num_pieces].position.y = j;
            board->pieces[board->num_pieces].value = 0;
            board->num_pieces++;
        }
    }
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->pieces[i * BOARD_SIZE + j].value);
        }
        printf("\n");
    }
}

int evaluate_board(Board *board, int player) {
    int score = 0;
    for (int i = 0; i < board->num_pieces; i++) {
        if (board->pieces[i].value == player) {
            score++;
        } else if (board->pieces[i].value == -player) {
            score--;
        }
    }
    return score;
}

int minimax(Board *board, int depth, int player) {
    if (depth == 0) {
        return evaluate_board(board, player);
    }

    int best_score = -100000;
    for (int i = 0; i < board->num_pieces; i++) {
        if (board->pieces[i].value == 0) {
            board->pieces[i].value = player;
            int score = -minimax(board, depth - 1, -player);
            board->pieces[i].value = 0;
            if (score > best_score) {
                best_score = score;
            }
        }
    }

    return best_score;
}

int main() {
    Board board;
    init_board(&board);
    print_board(&board);

    int best_score = -100000;
    int best_move;
    for (int i = 0; i < board.num_pieces; i++) {
        if (board.pieces[i].value == 0) {
            board.pieces[i].value = 1;
            int score = -minimax(&board, 3, -1);
            board.pieces[i].value = 0;
            if (score > best_score) {
                best_score = score;
                best_move = i;
            }
        }
    }

    printf("Best move: %d\n", best_move);
    return 0;
}