//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chess board
void initialize_board() {
    const char* initial_setup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initial_setup[i][j];
        }
    }
}

// Function to print the board
void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j] == ' ' ? '.' : board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

// Function to validate and move a piece
int move_piece(int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        printf("Invalid move: Out of bounds!\n");
        return 0;
    }

    if (board[from_row][from_col] == ' ') {
        printf("Invalid move: No piece at the source!\n");
        return 0;
    }

    // Perform the move
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = ' ';
    
    return 1;
}

// Function to make a random move for the AI
void ai_move() {
    int from_row, from_col, to_row, to_col;

    do {
        from_row = rand() % BOARD_SIZE;
        from_col = rand() % BOARD_SIZE;
        to_row = rand() % BOARD_SIZE;
        to_col = rand() % BOARD_SIZE;
    } while (!move_piece(from_row, from_col, to_row, to_col));
}

// Main function to play the game
int main() {
    srand(time(NULL));
    initialize_board();

    while (1) {
        print_board();

        char user_move[5];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(user_move, sizeof(user_move), stdin);

        int from_row = 8 - (user_move[1] - '0'); // Convert to matrix index
        int from_col = user_move[0] - 'a';       // Convert to matrix index
        int to_row = 8 - (user_move[4] - '0');   // Convert to matrix index
        int to_col = user_move[3] - 'a';         // Convert to matrix index

        if (!move_piece(from_row, from_col, to_row, to_col)) {
            continue; // Invalid move, ask for input again
        }

        // AI's turn
        ai_move();
    }

    return 0;
}