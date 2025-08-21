//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the chess board with pieces
void init_board() {
    const char* initial_position[BOARD_SIZE][BOARD_SIZE] = {
        {"r", "n", "b", "q", "k", "b", "n", "r"},
        {"p", "p", "p", "p", "p", "p", "p", "p"},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {"P", "P", "P", "P", "P", "P", "P", "P"},
        {"R", "N", "B", "Q", "K", "B", "N", "R"}
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initial_position[i][j][0];
        }
    }
}

// Print the chess board
void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

// Simple AI to make a random valid move (dummy function)
void ai_move() {
    int from_row, from_col, to_row, to_col;
    do {
        from_row = rand() % BOARD_SIZE;
        from_col = rand() % BOARD_SIZE;
        to_row = rand() % BOARD_SIZE;
        to_col = rand() % BOARD_SIZE;
    } while (board[from_row][from_col] == ' '); // Ensure the piece exists

    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = ' ';
}

// Function to check if the game is over (simplistic check for demo purposes)
int is_game_over() {
    int white_king = 0, black_king = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'K') white_king++;
            if (board[i][j] == 'k') black_king++;
        }
    }
    return white_king == 0 || black_king == 0;
}

int main() {
    char move[5];
    init_board();
    
    while (!is_game_over()) {
        print_board();
        printf("Your move (e.g. e2 e4): ");
        fgets(move, sizeof(move), stdin);
        
        // For the purpose of this example, we will just ignore user input validation
        int from_row = 8 - (move[1] - '0');
        int from_col = move[0] - 'a';
        int to_row = 8 - (move[4] - '0');
        int to_col = move[3] - 'a';
        
        // Move the piece
        char piece = board[from_row][from_col];
        board[to_row][to_col] = piece;
        board[from_row][from_col] = ' ';

        printf("AI is making a move...\n");
        ai_move();
    }

    printf("Game over!\n");
    return 0;
}