//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: complex
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

typedef struct Game {
    Node** board;
    int turn, winner;
} Game;

Game* initializeGame() {
    Game* game = malloc(sizeof(Game));
    game->board = malloc(sizeof(Node*) * BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[i] = malloc(sizeof(Node));
        game->board[i]->x = i;
        game->board[i]->y = -1;
        game->board[i]->next = NULL;
    }
    game->turn = 0;
    game->winner = -1;
    return game;
}

void playTurn(Game* game, int x) {
    if (game->board[x]->y != -1) {
        return;
    }
    game->board[x]->y = game->turn;
    game->turn++;
    checkWin(game);
}

void checkWin(Game* game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i]->y == game->turn) {
            game->winner = game->board[i]->x;
            return;
        }
    }
    game->winner = -1;
}

int main() {
    Game* game = initializeGame();
    playTurn(game, 0);
    playTurn(game, 1);
    playTurn(game, 2);
    playTurn(game, 0);
    playTurn(game, 1);
    playTurn(game, 2);
    playTurn(game, 0);
    playTurn(game, 1);
    playTurn(game, 2);
    checkWin(game);
    printf("The winner is: %d\n", game->winner);
    return 0;
}