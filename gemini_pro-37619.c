//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    WHITE,
    BLACK,
    KING
} Piece;

typedef struct {
    Piece piece;
    int x;
    int y;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for white, 1 for black
    int white_pieces;
    int black_pieces;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].piece = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].piece = BLACK;
            }
        }
    }

    for (int i = 5; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].piece = WHITE;
            }
        }
    }

    game->turn = 0;
    game->white_pieces = 12;
    game->black_pieces = 12;
}

void print_board(Game *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j].piece) {
                case EMPTY:
                    printf("  ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case KING:
                    printf("K ");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, int x1, int y1, int x2, int y2) {
    // Check if the starting square is valid
    if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[x1][y1].piece == EMPTY) {
        return 0;
    }

    // Check if the ending square is valid
    if (x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[x2][y2].piece != EMPTY) {
        return 0;
    }

    // Check if the move is diagonal
    if (abs(x2 - x1) != 1 || abs(y2 - y1) != 1) {
        return 0;
    }

    // Check if the move is forward
    if (game->turn == 0) {
        if (x2 < x1) {
            return 0;
        }
    } else {
        if (x2 > x1) {
            return 0;
        }
    }

    // Check if the move is a capture
    if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
        int x3 = (x1 + x2) / 2;
        int y3 = (y1 + y2) / 2;
        if (game->board[x3][y3].piece == EMPTY) {
            return 0;
        }
        if (game->board[x3][y3].piece == game->board[x1][y1].piece) {
            return 0;
        }
    }

    return 1;
}

void make_move(Game *game, int x1, int y1, int x2, int y2) {
    // Move the piece
    game->board[x2][y2].piece = game->board[x1][y1].piece;
    game->board[x1][y1].piece = EMPTY;

    // Check if the piece has become a king
    if (game->board[x2][y2].piece == WHITE && x2 == BOARD_SIZE - 1) {
        game->board[x2][y2].piece = KING;
    } else if (game->board[x2][y2].piece == BLACK && x2 == 0) {
        game->board[x2][y2].piece = KING;
    }

    // Check if a capture was made
    if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
        int x3 = (x1 + x2) / 2;
        int y3 = (y1 + y2) / 2;
        game->board[x3][y3].piece = EMPTY;
        if (game->board[x2][y2].piece == WHITE) {
            game->black_pieces--;
        } else {
            game->white_pieces--;
        }
    }

    // Switch turns
    game->turn = 1 - game->turn;
}

int is_game_over(Game *game) {
    // Check if there are any pieces left for either player
    if (game->white_pieces == 0 || game->black_pieces == 0) {
        return 1;
    }

    // Check if either player is unable to move
    int can_move = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].piece == WHITE || game->board[i][j].piece == KING) {
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (is_valid_move(game, i, j, i + k, j + l)) {
                            can_move = 1;
                            break;
                        }
                    }
                }
            }
            if (game->board[i][j].piece == BLACK || game->board[i][j].piece == KING) {
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (is_valid_move(game, i, j, i - k, j + l)) {
                            can_move = 1;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (!can_move) {
        return 1;
    }

    return 0;
}

int main() {
    Game game;
    init_game(&game);

    print_board(&game);

    while (!is_game_over(&game)) {
        printf("It is %s's turn.\n", game.turn == 0 ? "White" : "Black");

        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        if (is_valid_move(&game, x1, y1, x2, y2)) {
            make_move(&game, x1, y1, x2, y2);
            print_board(&game);
        } else {
            printf("Invalid move.\n");
        }
    }

    if (game.white_pieces == 0) {
        printf("Black wins!\n");
    } else if (game.black_pieces == 0) {
        printf("White wins!\n");
    } else {
        printf("Draw!\n");
    }

    return 0;
}