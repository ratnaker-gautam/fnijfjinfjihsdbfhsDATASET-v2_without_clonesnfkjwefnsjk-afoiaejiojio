//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    bool is_red;
    bool is_king;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void print_board(Board* board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->board[i][j];
            if (piece.is_red) {
                printf("R ");
            } else if (piece.is_king) {
                printf("K ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

bool is_valid_move(Board* board, Position from, Position to) {
    Piece piece = board->board[from.row][from.col];

    // Check if the piece is moving diagonally.
    if (abs(from.row - to.row) != abs(from.col - to.col)) {
        return false;
    }

    // Check if the piece is moving forward.
    if (piece.is_red && to.row < from.row) {
        return false;
    } else if (!piece.is_red && to.row > from.row) {
        return false;
    }

    // Check if the destination square is empty.
    if (board->board[to.row][to.col].is_red || board->board[to.row][to.col].is_king) {
        return false;
    }

    // Check if the piece is jumping over an opponent's piece.
    if (abs(from.row - to.row) == 2) {
        Position middle_square = {(from.row + to.row) / 2, (from.col + to.col) / 2};
        Piece middle_piece = board->board[middle_square.row][middle_square.col];

        if (!middle_piece.is_red && !middle_piece.is_king) {
            return false;
        }
    }

    return true;
}

void make_move(Board* board, Position from, Position to) {
    Piece piece = board->board[from.row][from.col];

    // Move the piece to the destination square.
    board->board[to.row][to.col] = piece;

    // Remove the piece from the original square.
    board->board[from.row][from.col].is_red = false;
    board->board[from.row][from.col].is_king = false;

    // Check if the piece has become a king.
    if (piece.is_red && to.row == 0) {
        piece.is_king = true;
    } else if (!piece.is_red && to.row == BOARD_SIZE - 1) {
        piece.is_king = true;
    }

    // Check if the piece has jumped over an opponent's piece.
    if (abs(from.row - to.row) == 2) {
        Position middle_square = {(from.row + to.row) / 2, (from.col + to.col) / 2};
        board->board[middle_square.row][middle_square.col].is_red = false;
        board->board[middle_square.row][middle_square.col].is_king = false;
    }
}

bool is_game_over(Board* board) {
    bool red_can_move = false;
    bool black_can_move = false;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->board[i][j];

            if (piece.is_red) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        Position from = {i, j};
                        Position to = {k, l};

                        if (is_valid_move(board, from, to)) {
                            red_can_move = true;
                        }
                    }
                }
            } else if (!piece.is_red) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        Position from = {i, j};
                        Position to = {k, l};

                        if (is_valid_move(board, from, to)) {
                            black_can_move = true;
                        }
                    }
                }
            }
        }
    }

    return !red_can_move && !black_can_move;
}

int main() {
    Board board;

    // Initialize the board.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].is_red = false;
            board.board[i][j].is_king = false;
        }
    }

    // Place the red pieces.
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board.board[i][j].is_red = true;
            }
        }
    }

    // Place the black pieces.
    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board.board[i][j].is_red = false;
            }
        }
    }

    // Play the game.
    while (!is_game_over(&board)) {
        // Get the player's move.
        Position from;
        Position to;

        printf("Enter the coordinates of the piece you want to move (row, column): ");
        scanf("%d %d", &from.row, &from.col);

        printf("Enter the coordinates of the square you want to move to (row, column): ");
        scanf("%d %d", &to.row, &to.col);

        // Validate the move.
        if (!is_valid_move(&board, from, to)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move.
        make_move(&board, from, to);

        // Print the board.
        print_board(&board);
    }

    // Print the game over message.
    printf("Game over!\n");

    return 0;
}