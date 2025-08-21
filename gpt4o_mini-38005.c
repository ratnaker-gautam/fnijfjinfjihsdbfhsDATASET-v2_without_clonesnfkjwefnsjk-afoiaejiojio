//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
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
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board[i], initial_setup[i]);
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool is_valid_move(int x1, int y1, int x2, int y2) {
    if (x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE || (x1 == x2 && y1 == y2)) {
        return false;
    }
    char moving_piece = board[x1][y1];
    char destination_piece = board[x2][y2];
    
    if (moving_piece == '.') {
        return false; // No piece to move
    }
    
    // Basic move validation: not capturing own piece
    if ((moving_piece < 'a' && destination_piece < 'a') || (moving_piece >= 'a' && destination_piece >= 'a')) {
        return false; // Cannot capture own pieces
    }

    // Implement specific piece move validation here (e.g., knights can jump, pawns move forward)
    // For simplicity, let's assume all moves are valid for this example.
    
    return true;
}

void make_move(int x1, int y1, int x2, int y2) {
    if (is_valid_move(x1, y1, x2, y2)) {
        board[x2][y2] = board[x1][y1];
        board[x1][y1] = '.';
    } else {
        printf("Invalid move from (%d,%d) to (%d,%d)\n", x1, y1, x2, y2);
    }
}

int evaluate_board() {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = board[i][j];
            if (piece >= 'A' && piece <= 'Z') {
                score += (piece == 'P' ? 1 : piece == 'R' ? 5 : piece == 'N' ? 3 : piece == 'B' ? 3 : piece == 'Q' ? 9 : 100);
            } else if (piece >= 'a' && piece <= 'z') {
                score -= (piece == 'p' ? 1 : piece == 'r' ? 5 : piece == 'n' ? 3 : piece == 'b' ? 3 : piece == 'q' ? 9 : 100);
            }
        }
    }
    return score;
}

int main() {
    initialize_board();
    print_board();
    
    while (true) {
        int x1, y1, x2, y2;
        printf("Enter your move (x1 y1 x2 y2): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        make_move(x1, y1, x2, y2);
        print_board();

        int score = evaluate_board();
        printf("Current board evaluation: %d\n", score);
    }

    return 0;
}