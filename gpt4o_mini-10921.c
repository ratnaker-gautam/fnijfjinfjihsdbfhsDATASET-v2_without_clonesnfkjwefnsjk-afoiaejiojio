//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

// Board representation
char board[SIZE][SIZE];

// Function prototypes
void initialize_board();
void print_board();
int is_valid_move(int src_row, int src_col, int dest_row, int dest_col, char player);
int move_piece(int src_row, int src_col, int dest_row, int dest_col, char player);
int check_win(char player);
void play_turn(char player);

int main() {
    char current_player = 'X';
    initialize_board();

    while (1) {
        print_board();
        play_turn(current_player);
        if (check_win(current_player)) {
            print_board();
            printf("Player %c wins!\n", current_player);
            break;
        }
        current_player = (current_player == 'X') ? 'O' : 'X'; // Switch player
    }

    return 0;
}

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                board[i][j] = 'X'; // Player 1 pieces
            } else if ((i + j) % 2 != 0 && i > 4) {
                board[i][j] = 'O'; // Player 2 pieces
            } else {
                board[i][j] = '.'; // Empty space
            }
        }
    }
}

void print_board() {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int src_row, int src_col, int dest_row, int dest_col, char player) {
    // Basic checks
    if (src_row < 0 || src_row >= SIZE || src_col < 0 || src_col >= SIZE || 
        dest_row < 0 || dest_row >= SIZE || dest_col < 0 || dest_col >= SIZE) {
        return 0;
    }
    if (board[src_row][src_col] != player) {
        return 0;
    }
    if (board[dest_row][dest_col] != '.') {
        return 0;
    }

    // Check moving direction and distance
    int direction = (player == 'X') ? 1 : -1; // Player X moves down, O moves up
    if (dest_row - src_row == direction && abs(dest_col - src_col) == 1) {
        return 1;
    }
    return 0;
}

int move_piece(int src_row, int src_col, int dest_row, int dest_col, char player) {
    if (is_valid_move(src_row, src_col, dest_row, dest_col, player)) {
        board[dest_row][dest_col] = player; // Move the piece
        board[src_row][src_col] = '.'; // Empty the source
        return 1;
    }
    return 0;
}

int check_win(char player) {
    char opponent = (player == 'X') ? 'O' : 'X';
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == opponent) {
                return 0; // Opponent still has pieces
            }
        }
    }
    return 1; // No opponent pieces, player wins
}

void play_turn(char player) {
    int src_row, src_col, dest_row, dest_col;

    while (1) {
        printf("Player %c, enter your move (src_row src_col dest_row dest_col): ", player);
        scanf("%d %d %d %d", &src_row, &src_col, &dest_row, &dest_col);
        
        if (move_piece(src_row, src_col, dest_row, dest_col, player)) {
            break; // Valid move
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}