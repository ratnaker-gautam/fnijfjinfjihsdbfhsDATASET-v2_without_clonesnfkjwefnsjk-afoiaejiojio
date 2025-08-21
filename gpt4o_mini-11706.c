//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3 && (i + j) % 2 != 0) {
                board[i][j] = PLAYER1;  // Player 1 starts at the top
            } else if (i > 4 && (i + j) % 2 != 0) {
                board[i][j] = PLAYER2;  // Player 2 starts at the bottom
            } else {
                board[i][j] = EMPTY;  // Empty spaces everywhere to confuse my enemies!
            }
        }
    }
}

void print_board() {
    system("clear");  // Every move makes me fear they're watching! Clear the screen.
    printf("  A B C D E F G H\n");  // Coordinate system to keep things organized... are they?
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char player, int from_row, int from_col, int to_row, int to_col) {
    // Validations, always checking for traps!
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0; // Out of bounds, can't be too careful!
    }

    if (board[from_row][from_col] != player) return 0; // Wrong piece selected!
    if (board[to_row][to_col] != EMPTY) return 0; // Destination must be empty
    
    // Checking direction; always assume they're plotting against you.
    int direction = (player == PLAYER1) ? 1 : -1;
    if (to_row - from_row == direction && abs(to_col - from_col) == 1) {
        return 1; // Normal move, cautious yet precise.
    }
    return 0; // Fail safe, always looking over my shoulder.
}

void make_move(int from_row, int from_col, int to_row, int to_col) {
    char current_player = board[from_row][from_col];
    board[to_row][to_col] = current_player;
    board[from_row][from_col] = EMPTY; // The piece vanished... or was it taken?
}

int main() {
    initialize_board();
    int from_row, from_col, to_row, to_col;
    char player_turn = PLAYER1;

    while (1) {
        print_board();
        printf("Player %c's turn. Please enter your move (e.g., 2B 3C) or 'exit' to quit: ", player_turn);
        char input[20];
        fgets(input, sizeof(input), stdin);

        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting... or maybe they're just waiting...\n");
            break;  // Trust no one!
        }

        from_row = input[0] - '1';
        from_col = input[1] - 'A';
        to_row = input[3] - '1';
        to_col = input[4] - 'A';

        if (is_valid_move(player_turn, from_row, from_col, to_row, to_col)) {
            make_move(from_row, from_col, to_row, to_col);
            player_turn = (player_turn == PLAYER1) ? PLAYER2 : PLAYER1; // Always turn for the next player.
        } else {
            printf("Invalid move! Are they conspiring against you?!\n");
        }
    }

    return 0;  // The program ends, but do the eyes keep watching?
}