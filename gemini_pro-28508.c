//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE -1
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = BLACK;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = WHITE;
            }
        }
    }
}

void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case BLACK:
                    printf("B ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
                case EMPTY:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

int get_player_move(int player) {
    int move;

    do {
        printf("Player %d, enter your move (row, column): ", player);
        scanf("%d %d", &move, &move);
    } while (move < 0 || move >= BOARD_SIZE || board[move][move] != player);

    return move;
}

int check_for_winner() {
    int black_count = 0;
    int white_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK) {
                black_count++;
            } else if (board[i][j] == WHITE) {
                white_count++;
            }
        }
    }

    if (black_count == 0) {
        return WHITE;
    } else if (white_count == 0) {
        return BLACK;
    } else {
        return EMPTY;
    }
}

int main() {
    int player = BLACK;
    int move;
    int winner;

    init_board();
    print_board();

    while ((winner = check_for_winner()) == EMPTY) {
        move = get_player_move(player);

        board[move][move] = EMPTY;

        // Check for jumps
        for (int i = -2; i <= 2; i++) {
            for (int j = -2; j <= 2; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }

                int nx = move + i;
                int ny = move + j;

                if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE && board[nx][ny] == -player) {
                    int nnx = nx + i;
                    int nny = ny + j;

                    if (nnx >= 0 && nnx < BOARD_SIZE && nny >= 0 && nny < BOARD_SIZE && board[nnx][nny] == EMPTY) {
                        board[nx][ny] = EMPTY;
                        board[nnx][nny] = player;

                        move = nnx;
                    }
                }
            }
        }

        player = -player;
        print_board();
    }

    printf("Player %d wins!\n", winner);

    return 0;
}