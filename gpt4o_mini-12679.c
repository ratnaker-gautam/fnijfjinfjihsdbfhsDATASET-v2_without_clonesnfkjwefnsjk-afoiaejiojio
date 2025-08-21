//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chess board
void initialize_board() {
    const char *initial_setup[BOARD_SIZE] = {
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
        strncpy(board[i], initial_setup[i], BOARD_SIZE);
    }
}

// Function to print the current state of the chess board
void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

// Function to convert algebraic notation to array indices
void convert_move(const char *move, int *from_x, int *from_y, int *to_x, int *to_y) {
    *from_x = BOARD_SIZE - (move[1] - '0');
    *from_y = move[0] - 'a';
    *to_x = BOARD_SIZE - (move[4] - '0');
    *to_y = move[3] - 'a';
}

// Function to make a move on the board
int make_move(const char *move) {
    int from_x, from_y, to_x, to_y;
    convert_move(move, &from_x, &from_y, &to_x, &to_y);

    if (from_x < 0 || from_x >= BOARD_SIZE || from_y < 0 || from_y >= BOARD_SIZE ||
        to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE) {
        printf("Invalid move...\n");
        return 0; // Invalid move
    }

    // Move piece
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = ' ';
    return 1; // Move successful
}

// Main function to run the chess game
int main() {
    initialize_board();
    print_board();
    
    char move[6]; // e.g., e2 to e4 -> "e2 e4"
    int turn = 0; // 0 for white, 1 for black
    
    printf("Welcome to the Cheerful Chess Game!\n");
    while (1) {
        printf("Player %s, enter your move (like e2 e4): ", (turn == 0) ? "White" : "Black");
        fgets(move, sizeof(move), stdin);
        
        if (strncmp(move, "exit", 4) == 0) {
            printf("Thanks for playing! Bye!\n");
            break;
        }
        
        if (make_move(move)) {
            print_board();
            turn = (turn + 1) % 2; // Change turn
        }
    }
    
    return 0;
}