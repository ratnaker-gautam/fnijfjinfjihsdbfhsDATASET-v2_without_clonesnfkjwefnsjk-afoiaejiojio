//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
    int player;
    int x;
    int y;
} Move;

void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case WHITE:
                    printf("W");
                    break;
                case BLACK:
                    printf("B");
                    break;
                case EMPTY:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}

int get_valid_moves(int board[BOARD_SIZE][BOARD_SIZE], int player, Move *moves) {
    int num_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player) {
                // Check for moves in all four directions
                if (i > 1 && board[i - 1][j] == (3 - player) && board[i - 2][j] == EMPTY) {
                    moves[num_moves].player = player;
                    moves[num_moves].x = i - 2;
                    moves[num_moves].y = j;
                    num_moves++;
                }
                if (i < BOARD_SIZE - 2 && board[i + 1][j] == (3 - player) && board[i + 2][j] == EMPTY) {
                    moves[num_moves].player = player;
                    moves[num_moves].x = i + 2;
                    moves[num_moves].y = j;
                    num_moves++;
                }
                if (j > 1 && board[i][j - 1] == (3 - player) && board[i][j - 2] == EMPTY) {
                    moves[num_moves].player = player;
                    moves[num_moves].x = i;
                    moves[num_moves].y = j - 2;
                    num_moves++;
                }
                if (j < BOARD_SIZE - 2 && board[i][j + 1] == (3 - player) && board[i][j + 2] == EMPTY) {
                    moves[num_moves].player = player;
                    moves[num_moves].x = i;
                    moves[num_moves].y = j + 2;
                    num_moves++;
                }
            }
        }
    }
    return num_moves;
}

int make_move(int board[BOARD_SIZE][BOARD_SIZE], Move move) {
    int dx = move.x - move.y;
    int dy = move.y - move.x;
    board[move.x][move.y] = move.player;
    board[move.x + dx][move.y + dy] = EMPTY;
    return 0;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, WHITE, BLACK, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, BLACK, WHITE, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}
    };

    int player = WHITE;
    while (1) {
        print_board(board);

        // Get valid moves for the current player
        Move moves[BOARD_SIZE * BOARD_SIZE];
        int num_moves = get_valid_moves(board, player, moves);

        if (num_moves == 0) {
            printf("No valid moves for player %d. Game over.\n", player);
            break;
        }

        // Get the player's move
        int move_index;
        printf("Player %d, enter your move (e.g. 3 4): ", player);
        scanf("%d %d", &move_index, &move_index);

        // Make the move
        make_move(board, moves[move_index - 1]);

        // Switch players
        player = 3 - player;
    }

    return 0;
}