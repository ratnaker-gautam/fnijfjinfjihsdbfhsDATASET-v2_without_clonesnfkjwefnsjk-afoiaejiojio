//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define KING_POWER 3

// Structure to represent a piece on the board
typedef struct piece_s {
    char color;
    int position;
} piece_t;

// Structure to represent a move
typedef struct move_s {
    piece_t start;
    piece_t end;
    int steps;
} move_t;

// Function to create a new move
move_t* create_move(piece_t start, piece_t end, int steps) {
    move_t* move = malloc(sizeof(move_t));
    move->start = start;
    move->end = end;
    move->steps = steps;
    return move;
}

// Function to print the board
void print_board(piece_t* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i*BOARD_SIZE + j].color);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a move is valid
bool is_valid_move(piece_t* board, piece_t start, piece_t end) {
    // Check if the start and end positions are the same
    if (start.position == end.position) {
        return false;
    }

    // Check if the start and end positions are on the same row or column
    if (start.position % BOARD_SIZE == end.position % BOARD_SIZE) {
        int diff = abs(start.position - end.position);
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (board[i*BOARD_SIZE + start.position].color!= board[i*BOARD_SIZE + end.position].color) {
                return false;
            }
        }
    }

    return true;
}

// Function to make a move
void make_move(piece_t* board, move_t* move) {
    // Check if the move is valid
    if (!is_valid_move(board, move->start, move->end)) {
        printf("Invalid move.\n");
        return;
    }

    // Update the board with the new position of the piece
    board[move->start.position].position = move->end.position;
    board[move->end.position].position = move->start.position;

    // Check if the piece is a king
    if (board[move->start.position].color == 'K' || board[move->end.position].color == 'K') {
        int steps = move->steps;

        // Update the position of the king on the board
        board[move->end.position].color = 'K';
        board[move->start.position].color = 'K';

        // Move the king forward
        while (steps > 0) {
            int position = move->start.position;

            // Check if the king can move forward
            if (position % BOARD_SIZE == 0 || board[position - 1*BOARD_SIZE].color!= 'K') {
                board[position - 1*BOARD_SIZE].color = board[position].color;
                board[position].color = 'K';
                position -= 1*BOARD_SIZE;
                steps--;
            } else {
                break;
            }
        }
    }
}

// Function to run the game
void run_game(piece_t* board) {
    int white_turn = 1;
    int game_over = 0;

    while (!game_over) {
        printf("It is White's turn.\n");
        print_board(board);

        printf("Enter your move (row, column): ");
        int row, column;
        scanf("%d%d", &row, &column);

        piece_t start = { 'W', row*BOARD_SIZE + column };
        piece_t end = { 'W', row*BOARD_SIZE + (column + 1) % BOARD_SIZE };

        printf("Enter the number of steps: ");
        int steps;
        scanf("%d", &steps);

        move_t* move = create_move(start, end, steps);

        if (is_valid_move(board, start, end)) {
            make_move(board, move);
            game_over = (white_turn == 1);
            white_turn =!white_turn;
        } else {
            printf("Invalid move.\n");
        }
    }

    if (white_turn == 1) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }
}

int main() {
    piece_t board[BOARD_SIZE*BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE*BOARD_SIZE; i++) {
        board[i].color = 'B';
        board[i].position = i;
    }

    run_game(board);

    return 0;
}