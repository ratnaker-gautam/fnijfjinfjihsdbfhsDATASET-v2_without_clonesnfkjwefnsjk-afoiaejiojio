//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int thread_id;
} ChessBoard;

void initialize_board(ChessBoard *chess_board) {
    const char *initial_setup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    memcpy(chess_board->board, initial_setup, sizeof(chess_board->board));
}

void display_board(const ChessBoard *chess_board) {
    printf("Current Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chess_board->board[i][j]);
        }
        printf("\n");
    }
}

void *evaluate_position(void *arg) {
    ChessBoard *chess_board = (ChessBoard *)arg;
    
    // A dummy evaluation function just for demonstration
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chess_board->board[i][j] == 'P') score += 1; // Pawns
            else if (chess_board->board[i][j] == 'p') score -= 1; // Enemy Pawns
        }
    }
    
    printf("Thread %d evaluates the position score: %d\n", chess_board->thread_id, score);
    pthread_exit(NULL);
}

void *make_move(void *arg) {
    ChessBoard *chess_board = (ChessBoard *)arg;

    // Move a pawn for demonstration
    if (chess_board->board[6][0] == 'P') {
        chess_board->board[5][0] = 'P'; // Move pawn from A7 to A6
        chess_board->board[6][0] = '.'; // Remove the pawn from A7
        printf("Thread %d makes a move: A7 to A6\n", chess_board->thread_id);
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[2];
    ChessBoard chess_board;
    initialize_board(&chess_board);

    // Display the initial board
    display_board(&chess_board);

    // Launch evaluation thread
    chess_board.thread_id = 1;
    pthread_create(&threads[0], NULL, evaluate_position, (void *)&chess_board);
    
    // Launch move-making thread
    chess_board.thread_id = 2;
    pthread_create(&threads[1], NULL, make_move, (void *)&chess_board);

    // Wait for threads to finish
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the board after move
    display_board(&chess_board);

    return 0;
}