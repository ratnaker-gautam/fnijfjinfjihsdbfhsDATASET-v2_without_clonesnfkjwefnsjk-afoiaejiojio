//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

typedef enum { EMPTY, PLAYER_X, PLAYER_O } Cell;
typedef struct {
    Cell board[SIZE][SIZE];
    Cell currentPlayer;
} Game;

void initGame(Game *game) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            game->board[i][j] = EMPTY;
    game->currentPlayer = PLAYER_X;
}

void printBoard(Game *game) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char cell = ' ';
            switch (game->board[i][j]) {
                case PLAYER_X: cell = 'X'; break;
                case PLAYER_O: cell = 'O'; break;
                default: break;
            }
            printf(" %c ", cell);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
}

int isWinningMove(Game *game, Cell player) {
    for (int i = 0; i < SIZE; i++) {
        if ((game->board[i][0] == player && game->board[i][1] == player && game->board[i][2] == player) ||
            (game->board[0][i] == player && game->board[1][i] == player && game->board[2][i] == player)) {
            return 1;
        }
    }
    if ((game->board[0][0] == player && game->board[1][1] == player && game->board[2][2] == player) ||
        (game->board[0][2] == player && game->board[1][1] == player && game->board[2][0] == player)) {
        return 1;
    }
    return 0;
}

int isBoardFull(Game *game) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (game->board[i][j] == EMPTY) return 0;
    return 1;
}

void switchPlayer(Game *game) {
    if (game->currentPlayer == PLAYER_X) {
        game->currentPlayer = PLAYER_O;
    } else {
        game->currentPlayer = PLAYER_X;
    }
}

void getPlayerMove(Game *game) {
    int row, col;
    while (1) {
        printf("Player %c, enter your move (row and column): ", game->currentPlayer == PLAYER_X ? 'X' : 'O');
        scanf("%d%d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && game->board[row][col] == EMPTY) {
            game->board[row][col] = game->currentPlayer;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void getComputerMove(Game *game) {
    int bestScore = -1000;
    int move[2] = {-1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                game->board[i][j] = PLAYER_O;
                int score = minimax(game, 0, 0);
                game->board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }

    if (move[0] != -1 && move[1] != -1) {
        game->board[move[0]][move[1]] = PLAYER_O;
    }
}

int minimax(Game *game, int depth, int isMaximizing) {
    if (isWinningMove(game, PLAYER_O)) return 10 - depth;
    if (isWinningMove(game, PLAYER_X)) return depth - 10;
    if (isBoardFull(game)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == EMPTY) {
                    game->board[i][j] = PLAYER_O;
                    int score = minimax(game, depth + 1, 0);
                    game->board[i][j] = EMPTY;
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == EMPTY) {
                    game->board[i][j] = PLAYER_X;
                    int score = minimax(game, depth + 1, 1);
                    game->board[i][j] = EMPTY;
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int main() {
    Game game;
    initGame(&game);
    printBoard(&game);

    while (1) {
        if (game.currentPlayer == PLAYER_X) {
            getPlayerMove(&game);
            printBoard(&game);
            if (isWinningMove(&game, PLAYER_X)) {
                printf("Player X wins!\n");
                break;
            }
        } else {
            getComputerMove(&game);
            printBoard(&game);
            if (isWinningMove(&game, PLAYER_O)) {
                printf("Player O wins!\n");
                break;
            }
        }
        
        if (isBoardFull(&game)) {
            printf("It's a draw!\n");
            break;
        }

        switchPlayer(&game);
    }

    return 0;
}