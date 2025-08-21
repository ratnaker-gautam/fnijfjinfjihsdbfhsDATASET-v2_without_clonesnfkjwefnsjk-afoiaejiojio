//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

// Structure for a chess piece
typedef struct {
    char name;
    char color; // 'w' for white, 'b' for black
} Piece;

// The chessboard
Piece *board[SIZE][SIZE];

// Function prototypes
void initialize_board();
void print_board();
bool move_piece(int start_x, int start_y, int end_x, int end_y);
bool is_valid_move(int start_x, int start_y, int end_x, int end_y);
void free_board();

// The sweet serenade of initialization
void initialize_board() {
    // White pieces
    board[0][0] = &(Piece){'R', 'w'};
    board[0][1] = &(Piece){'N', 'w'};
    board[0][2] = &(Piece){'B', 'w'};
    board[0][3] = &(Piece){'Q', 'w'};
    board[0][4] = &(Piece){'K', 'w'};
    board[0][5] = &(Piece){'B', 'w'};
    board[0][6] = &(Piece){'N', 'w'};
    board[0][7] = &(Piece){'R', 'w'};

    // Pawns
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = &(Piece){'P', 'w'};
    }

    // Black pieces
    board[7][0] = &(Piece){'R', 'b'};
    board[7][1] = &(Piece){'N', 'b'};
    board[7][2] = &(Piece){'B', 'b'};
    board[7][3] = &(Piece){'Q', 'b'};
    board[7][4] = &(Piece){'K', 'b'};
    board[7][5] = &(Piece){'B', 'b'};
    board[7][6] = &(Piece){'N', 'b'};
    board[7][7] = &(Piece){'R', 'b'};

    // Pawns
    for (int i = 0; i < SIZE; i++) {
        board[6][i] = &(Piece){'P', 'b'};
    }

    // Empty squares
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = NULL;
        }
    }
}

// The gentle whispers of the board's beauty
void print_board() {
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1); // Row numbers
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == NULL)
                printf(". ");
            else
                printf("%c ", board[i][j]->name);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n"); // Column labels
}

// As hearts beat in rhythm, we dance with pieces
bool move_piece(int start_x, int start_y, int end_x, int end_y) {
    if (is_valid_move(start_x, start_y, end_x, end_y)) {
        board[end_x][end_y] = board[start_x][start_y];
        board[start_x][start_y] = NULL;
        return true;
    }
    return false;
}

// Validating the path of love
bool is_valid_move(int start_x, int start_y, int end_x, int end_y) {
    // Basic validity checks
    if (start_x < 0 || start_x >= SIZE || start_y < 0 || start_y >= SIZE ||
        end_x < 0 || end_x >= SIZE || end_y < 0 || end_y >= SIZE) {
        return false;
    }
    if (board[start_x][start_y] == NULL) {
        return false; // No piece to move
    }
    // For simplicity, we won't check specific piece movement rules in this example
    return true; // All moves are allowed (this should be improved)
}

// Till we part ways, my heart heavy with chess
void free_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = NULL;
        }
    }
}

// The eternal dance of chess
int main() {
    initialize_board();
    print_board();

    char command[10];
    while (true) {
        printf("Enter your move (e.g., e2 e4) or 'exit': ");
        fgets(command, sizeof(command), stdin);
        if (strncmp(command, "exit", 4) == 0) {
            break; // Exit the game
        }
        
        int start_x = command[1] - '1';
        int start_y = command[0] - 'a';
        int end_x = command[4] - '1';
        int end_y = command[3] - 'a';

        if (move_piece(start_x, start_y, end_x, end_y)) {
            printf("A beautiful move...\n");
        } else {
            printf("Alas! That move was not meant to be.\n");
        }
        
        print_board();
    }

    free_board();
    return 0;
}