//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY ' '

typedef struct {
    char color;
    int x;
    int y;
} piece;

typedef struct {
    piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} game;

void print_board(game *g) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", g->board[i][j].color);
        }
        printf("\n");
    }
}

int is_valid_move(game *g, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE) {
        return 0;
    }
    if (x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
        return 0;
    }
    if (g->board[x1][y1].color == EMPTY) {
        return 0;
    }
    if (g->board[x1][y1].color == g->board[x2][y2].color) {
        return 0;
    }
    if (abs(x1 - x2) != 1 || abs(y1 - y2) != 1) {
        return 0;
    }
    return 1;
}

int make_move(game *g, int x1, int y1, int x2, int y2) {
    if (!is_valid_move(g, x1, y1, x2, y2)) {
        return 0;
    }

    g->board[x2][y2].color = g->board[x1][y1].color;
    g->board[x1][y1].color = EMPTY;

    if (abs(x2 - x1) == 2) {
        int x3 = (x1 + x2) / 2;
        int y3 = (y1 + y2) / 2;
        g->board[x3][y3].color = EMPTY;
    }

    g->turn = (g->turn == WHITE) ? BLACK : WHITE;

    return 1;
}

int is_game_over(game *g) {
    int white_count = 0;
    int black_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g->board[i][j].color == WHITE) {
                white_count++;
            } else if (g->board[i][j].color == BLACK) {
                black_count++;
            }
        }
    }

    if (white_count == 0 || black_count == 0) {
        return 1;
    }

    return 0;
}

int main() {
    game g;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            g.board[i][j].color = EMPTY;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    g.board[i][j].color = BLACK;
                } else if (i > 4) {
                    g.board[i][j].color = WHITE;
                }
            }
        }
    }

    // Game loop
    while (!is_game_over(&g)) {
        // Print the board
        print_board(&g);

        // Get the player's move
        int x1, y1, x2, y2;
        printf("Enter your move (x1, y1, x2, y2): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        // Make the move
        if (!make_move(&g, x1 - 1, y1 - 1, x2 - 1, y2 - 1)) {
            printf("Invalid move. Try again.\n");
        }
    }

    // Print the final board
    print_board(&g);

    // Declare the winner
    int white_count = 0;
    int black_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g.board[i][j].color == WHITE) {
                white_count++;
            } else if (g.board[i][j].color == BLACK) {
                black_count++;
            }
        }
    }

    if (white_count > black_count) {
        printf("White wins!\n");
    } else if (black_count > white_count) {
        printf("Black wins!\n");
    } else {
        printf("Draw!\n");
    }

    return 0;
}