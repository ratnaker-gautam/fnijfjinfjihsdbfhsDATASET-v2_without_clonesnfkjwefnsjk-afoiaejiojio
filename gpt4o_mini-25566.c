//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'O'
#define PLAYER2 'X'

char board[SIZE][SIZE];

void initialize_board() {
    // Initialize the board with empty spaces and players
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                board[i][j] = PLAYER1;
            } else if ((i + j) % 2 == 1 && i > 4) {
                board[i][j] = PLAYER2;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void print_board() {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_x, int from_y, int to_x, int to_y, char player) {
    // Check boundaries
    if (to_x < 0 || to_x >= SIZE || to_y < 0 || to_y >= SIZE) return 0;

    // Check if moving to an empty space
    if (board[to_x][to_y] != EMPTY) return 0;

    // Calculate direction based on player
    int direction = (player == PLAYER1) ? 1 : -1;
    if (from_x + direction == to_x && (from_y + 1 == to_y || from_y - 1 == to_y)) {
        return 1; // Normal move
    }

    // Check for captures
    if (from_x + 2 * direction == to_x && (from_y + 2 == to_y || from_y - 2 == to_y)) {
        int middle_x = from_x + direction;
        int middle_y = from_y + (to_y > from_y ? 1 : -1); // Determine middle piece
        if (board[middle_x][middle_y] != EMPTY && board[middle_x][middle_y] != player) {
            return 2; // Capture move
        }
    }
    return 0;
}

void make_move(int from_x, int from_y, int to_x, int to_y, char player) {
    // Perform the move
    board[to_x][to_y] = player;
    board[from_x][from_y] = EMPTY;

    // Check if a piece is captured
    if (abs(to_x - from_x) == 2) {
        int middle_x = (from_x + to_x) / 2;
        int middle_y = (from_y + to_y) / 2;
        board[middle_x][middle_y] = EMPTY; // Remove captured piece
    }
}

int check_winner() {
    int player1_count = 0, player2_count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER1) player1_count++;
            if (board[i][j] == PLAYER2) player2_count++;
        }
    }
    if (player1_count == 0) return 2; // Player 2 wins
    if (player2_count == 0) return 1; // Player 1 wins
    return 0; // No winner yet
}

int main() {
    initialize_board();
    int from_x, from_y, to_x, to_y;
    char player = PLAYER1;
    int winner = 0;

    while (winner == 0) {
        print_board();
        printf("Player %c's turn. Enter your move (e.g. 'A1 B2'): ", player);
        char from_col, to_col;
        scanf(" %c%d %c%d", &from_col, &from_x, &to_col, &to_x);
        from_y = from_col - 'A';
        to_y = to_col - 'A';
        from_x--, to_x--; // Adjust for 0-indexing

        int move_result = is_valid_move(from_x, from_y, to_x, to_y, player);
        if (move_result > 0) {
            make_move(from_x, from_y, to_x, to_y, player);
            // Switch player
            player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Invalid move. Try again.\n");
        }

        winner = check_winner();
    }

    printf("Player %c wins!\n", (winner == 1) ? PLAYER1 : PLAYER2);
    print_board();
    return 0;
}