//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE];
char player1 = 'X', player2 = 'O';

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == ' ';
}

int is_game_over() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    // Check for a tie
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0) {
        return 2;
    }

    return 0;
}

int minimax(char player, int depth) {
    int best_score = (player == player1) ? -1000 : 1000;
    int best_row = -1, best_col = -1;

    if (is_game_over() != 0) {
        return (is_game_over() == 1) ? (player == player1 ? -10 : 10) : 0;
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_valid_move(i, j)) {
                board[i][j] = player;
                int score = -minimax(player == player1 ? player2 : player1, depth + 1);
                board[i][j] = ' ';
                if (player == player1) {
                    if (score > best_score) {
                        best_score = score;
                        best_row = i;
                        best_col = j;
                    }
                } else {
                    if (score < best_score) {
                        best_score = score;
                        best_row = i;
                        best_col = j;
                    }
                }
            }
        }
    }

    if (depth == 0) {
        printf("AI move: (%d, %d)\n", best_row, best_col);
        board[best_row][best_col] = player;
    }

    return best_score;
}

int main() {
    int game_status = 0;
    char player = player1;

    init_board();
    print_board();

    while (game_status == 0) {
        int row, col;

        if (player == player1) {
            printf("Your move: ");
            scanf("%d %d", &row, &col);
            while (!is_valid_move(row, col)) {
                printf("Invalid move. Try again: ");
                scanf("%d %d", &row, &col);
            }
            board[row][col] = player;
        } else {
            minimax(player, 0);
        }

        print_board();

        game_status = is_game_over();
        player = (player == player1) ? player2 : player1;
    }

    if (game_status == 1) {
        printf("Player %c wins!\n", (player == player1) ? player2 : player1);
    } else {
        printf("Tie game.\n");
    }

    return 0;
}