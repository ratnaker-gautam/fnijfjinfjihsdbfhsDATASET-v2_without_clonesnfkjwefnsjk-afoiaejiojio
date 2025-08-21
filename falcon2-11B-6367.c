//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x;
    int y;
    char direction;
} Coordinate;

typedef struct {
    Coordinate start;
    Coordinate end;
} Move;

typedef struct {
    Move moves[8];
    bool gameOver;
    int turn;
} Game;

Game createGame() {
    Game game;
    game.gameOver = false;
    game.turn = 0;
    return game;
}

void printBoard(Game *game) {
    printf(" 0 1 2 3 4 5 6 7\n");
    printf("%c%c%c%c%c%c%c%c\n", 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H');
    printf("%c%c%c%c%c%c%c%c\n", '1', '2', '3', '4', '5', '6', '7', '8');
    printf("%c%c%c%c%c%c%c%c\n", '9', '10', '11', '12', '13', '14', '15', '16');
    printf(" 0 1 2 3 4 5 6 7\n");
}

void printMoves(Game *game) {
    if (game->gameOver) {
        printf("Game Over\n");
        return;
    }
    if (game->turn == 0) {
        printf("Player 1's turn:\n");
    } else {
        printf("Player 2's turn:\n");
    }
    int i;
    for (i = 0; i < 8; i++) {
        printf("Move %d: %d -> %d\n", i+1, game->moves[i].start.x, game->moves[i].end.x);
    }
}

bool isMoveLegal(Game *game, int move) {
    if (game->gameOver) {
        return false;
    }
    if (game->turn % 2 == 0) {
        return move >= 0 && move <= 7;
    } else {
        return move >= 8 && move <= 15;
    }
}

bool isMoveValid(Game *game, int move) {
    if (game->gameOver) {
        return false;
    }
    if (game->turn % 2 == 0) {
        return game->moves[move].start.y >= 0 && game->moves[move].start.y <= 7;
    } else {
        return game->moves[move].end.y >= 0 && game->moves[move].end.y <= 7;
    }
}

void makeMove(Game *game, int move) {
    if (game->gameOver) {
        return;
    }
    if (game->turn % 2 == 0) {
        if (!isMoveLegal(game, move)) {
            printf("Illegal move\n");
            return;
        }
        if (!isMoveValid(game, move)) {
            printf("Move invalid\n");
            return;
        }
        game->moves[move].start.x = game->moves[move].start.y;
        game->moves[move].start.y = game->moves[move].end.y;
        game->moves[move].end.y = game->moves[move].start.y;
        game->moves[move].end.x = game->moves[move].start.x;
        game->turn++;
    } else {
        if (!isMoveLegal(game, move)) {
            printf("Illegal move\n");
            return;
        }
        if (!isMoveValid(game, move)) {
            printf("Move invalid\n");
            return;
        }
        game->moves[move].start.x = game->moves[move].start.y;
        game->moves[move].start.y = game->moves[move].end.y;
        game->moves[move].end.y = game->moves[move].start.y;
        game->moves[move].end.x = game->moves[move].start.x;
        game->turn++;
    }
}

int main() {
    Game game = createGame();
    printBoard(&game);
    printMoves(&game);
    while (!game.gameOver) {
        int move;
        printf("Enter move (0-7 for player 1, 8-15 for player 2): ");
        scanf("%d", &move);
        makeMove(&game, move);
        printBoard(&game);
        printMoves(&game);
    }
    printf("Game Over\n");
    return 0;
}