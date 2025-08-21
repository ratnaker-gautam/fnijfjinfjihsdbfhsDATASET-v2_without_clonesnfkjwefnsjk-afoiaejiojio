//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define TITLE "=== CyberChess 2099 ==="
#define PROMPT ">> Enter your move (e.g., e2 e4): "
#define BUFFER_SIZE 100

char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void initialize_board();
void display_board();
bool is_valid_move(char *move);
void make_move(char *move);

int main() {
    char move[BUFFER_SIZE];
    initialize_board();

    printf("%s\n\n", TITLE);
    
    while (true) {
        display_board();
        printf(PROMPT);
        
        if (!fgets(move, BUFFER_SIZE, stdin)) {
            printf("Error reading input.\n");
            continue;
        }

        // Trim newline from input
        move[strcspn(move, "\n")] = 0;

        if (strcmp(move, "exit") == 0) break; // Exit command
        
        if (!is_valid_move(move)) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        make_move(move);
    }

    printf("Shutting down CyberChess...\n");
    return 0;
}

void initialize_board() {
    const char *initial_setup[BOARD_SIZE] = {
        "rnbqkbnr", 
        "pppppppp", 
        "--------", 
        "--------", 
        "--------", 
        "--------", 
        "PPPPPPPP", 
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(board[i], initial_setup[i], BOARD_SIZE);
    }
}

void display_board() {
    printf("\nBoard State:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j] == '-' ? '.' : board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(char *move) {
    // Very basic validation for move format (e2 e4)
    if (strlen(move) != 5 || move[2] != ' ') return false;
    // Simple range check for basic chessboard cells
    if ((move[0] < 'a' || move[0] > 'h') || 
        (move[1] < '1' || move[1] > '8') || 
        (move[3] < 'a' || move[3] > 'h') || 
        (move[4] < '1' || move[4] > '8')) {
        return false;
    }
    return true;
}

void make_move(char *move) {
    int from_col = move[0] - 'a';
    int from_row = 8 - (move[1] - '0');
    int to_col = move[3] - 'a';
    int to_row = 8 - (move[4] - '0');

    // Move the piece
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = '-';
    
    printf("Move executed: %s\n", move);
}