//GEMINI-pro DATASET v1.0 Category: Game ; Style: Dennis Ritchie
#include <stdio.h>
#define BOARD_SIZE 8
#define BLACK 1
#define WHITE -1

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int i, j, turn = BLACK;

    // initialize the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // set the starting positions
    board[3][3] = WHITE;
    board[3][4] = BLACK;
    board[4][3] = BLACK;
    board[4][4] = WHITE;

    // print the board
    printf("  ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%2d", i);
    }
    printf("\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%2d", i);
        for (j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case BLACK:
                    printf(" B");
                    break;
                case WHITE:
                    printf(" W");
                    break;
                default:
                    printf("  ");
            }
        }
        printf("\n");
    }

    // main game loop
    while (1) {
        // get the player's move
        printf("Enter your move (row, column): ");
        scanf("%d %d", &i, &j);

        // check if the move is valid
        if (i < 0 || i >= BOARD_SIZE || j < 0 || j >= BOARD_SIZE || board[i][j] != 0) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // make the move
        board[i][j] = turn;

        // flip the opponent's pieces
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) {
                    continue;
                }
                int x = i + dx;
                int y = j + dy;
                while (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == -turn) {
                    x += dx;
                    y += dy;
                }
                if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == turn) {
                    while (x != i || y != j) {
                        x -= dx;
                        y -= dy;
                        board[x][y] = turn;
                    }
                }
            }
        }

        // print the board
        printf("  ");
        for (i = 0; i < BOARD_SIZE; i++) {
            printf("%2d", i);
        }
        printf("\n");
        for (i = 0; i < BOARD_SIZE; i++) {
            printf("%2d", i);
            for (j = 0; j < BOARD_SIZE; j++) {
                switch (board[i][j]) {
                    case BLACK:
                        printf(" B");
                        break;
                    case WHITE:
                        printf(" W");
                        break;
                    default:
                        printf("  ");
                }
            }
            printf("\n");
        }

        // check if the game is over
        int black_count = 0;
        int white_count = 0;
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == BLACK) {
                    black_count++;
                } else if (board[i][j] == WHITE) {
                    white_count++;
                }
            }
        }
        if (black_count == 0 || white_count == 0) {
            printf("Game over. ");
            if (black_count > white_count) {
                printf("Black wins!\n");
            } else if (white_count > black_count) {
                printf("White wins!\n");
            } else {
                printf("Tie!\n");
            }
            break;
        }

        // switch turns
        turn = -turn;
    }

    return 0;
}