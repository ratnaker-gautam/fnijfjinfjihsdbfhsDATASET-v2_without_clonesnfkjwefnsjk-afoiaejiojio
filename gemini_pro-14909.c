//GEMINI-pro DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    char symbol;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
    int winner;
} Game;

void init_game(Game *game) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].symbol = ' ';
        }
    }
    game->board[3][3].symbol = 'O';
    game->board[4][4].symbol = 'O';
    game->board[3][4].symbol = 'X';
    game->board[4][3].symbol = 'X';
    game->turn = 1;
    game->winner = 0;
}

void print_board(Game *game) {
    int i, j;
    printf("   ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j].symbol);
        }
        printf("\n");
    }
}

int check_winner(Game *game) {
    int i, j;
    int count;
    // Check rows
    for (i = 0; i < BOARD_SIZE; i++) {
        count = 0;
        for (j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].symbol == 'X') {
                count++;
            } else if (game->board[i][j].symbol == 'O') {
                count--;
            }
        }
        if (abs(count) == BOARD_SIZE) {
            return count > 0 ? 1 : 2;
        }
    }
    // Check columns
    for (j = 0; j < BOARD_SIZE; j++) {
        count = 0;
        for (i = 0; i < BOARD_SIZE; i++) {
            if (game->board[i][j].symbol == 'X') {
                count++;
            } else if (game->board[i][j].symbol == 'O') {
                count--;
            }
        }
        if (abs(count) == BOARD_SIZE) {
            return count > 0 ? 1 : 2;
        }
    }
    // Check diagonals
    count = 0;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i][i].symbol == 'X') {
            count++;
        } else if (game->board[i][i].symbol == 'O') {
            count--;
        }
    }
    if (abs(count) == BOARD_SIZE) {
        return count > 0 ? 1 : 2;
    }
    count = 0;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i][BOARD_SIZE - 1 - i].symbol == 'X') {
            count++;
        } else if (game->board[i][BOARD_SIZE - 1 - i].symbol == 'O') {
            count--;
        }
    }
    if (abs(count) == BOARD_SIZE) {
        return count > 0 ? 1 : 2;
    }
    return 0;
}

int make_move(Game *game, int x, int y) {
    if (game->board[x][y].symbol != ' ') {
        return 0;
    }
    if (game->turn == 1) {
        game->board[x][y].symbol = 'X';
    } else {
        game->board[x][y].symbol = 'O';
    }
    game->turn *= -1;
    game->winner = check_winner(game);
    return 1;
}

int main() {
    Game game;
    int x, y;
    srand(time(NULL));
    init_game(&game);
    while (game.winner == 0) {
        print_board(&game);
        if (game.turn == 1) {
            printf("Player 1's turn (X): ");
        } else {
            printf("Player 2's turn (O): ");
        }
        scanf("%d %d", &x, &y);
        if (!make_move(&game, x, y)) {
            printf("Invalid move.\n");
        }
    }
    print_board(&game);
    if (game.winner == 1) {
        printf("Player 1 wins!\n");
    } else if (game.winner == 2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Draw!\n");
    }
    return 0;
}