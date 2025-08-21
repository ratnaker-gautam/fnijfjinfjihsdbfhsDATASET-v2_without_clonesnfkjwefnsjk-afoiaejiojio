//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 8
#define MAX_DEPTH 4

typedef struct {
    int board[MAX_SIZE][MAX_SIZE];
    int player;
    int turn;
    int depth;
} Game;

Game* create_game() {
    Game* game = (Game*) malloc(sizeof(Game));
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            game->board[i][j] = rand() % 2;
        }
    }
    game->player = 0;
    game->turn = 0;
    game->depth = MAX_DEPTH;
    return game;
}

void free_game(Game* game) {
    free(game);
}

void display_board(Game* game) {
    printf("Player %d's Turn\n", game->player);
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (game->board[i][j] == 0) {
                printf(" ");
            } else if (game->board[i][j] == 1) {
                printf("X ");
            } else if (game->board[i][j] == 2) {
                printf("O ");
            }
        }
        printf("\n");
    }
}

void move(Game* game, int row, int col) {
    if (game->board[row][col]!= 0) {
        return;
    }
    if (game->board[row][col] == 1) {
        game->player = 2;
    } else {
        game->player = 1;
    }
    game->turn++;
    game->depth--;
    int move_count = 0;
    int moves[MAX_SIZE][MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (game->board[i][j] == 0) {
                moves[i][j] = 1;
                move_count++;
            }
        }
    }
    if (move_count == 0) {
        game->turn = -1;
        game->depth = MAX_DEPTH;
        return;
    }
    if (game->turn % 2 == 0) {
        int max_score = -1;
        int max_move = -1;
        for (int i = 0; i < MAX_SIZE; i++) {
            for (int j = 0; j < MAX_SIZE; j++) {
                if (moves[i][j] == 1) {
                    int score = get_score(game, i, j);
                    if (score > max_score) {
                        max_score = score;
                        max_move = i * MAX_SIZE + j;
                    }
                }
            }
        }
        if (max_move!= -1) {
            int target = game->board[max_move / MAX_SIZE][max_move % MAX_SIZE];
            if (target == 0) {
                game->board[max_move / MAX_SIZE][max_move % MAX_SIZE] = game->player;
                game->depth = MAX_DEPTH;
                return;
            } else if (target == game->player) {
                game->depth = MAX_DEPTH;
                return;
            } else {
                game->board[max_move / MAX_SIZE][max_move % MAX_SIZE] = target;
                game->depth = MAX_DEPTH;
                return;
            }
        }
    } else {
        int max_score = -1;
        int max_move = -1;
        for (int i = 0; i < MAX_SIZE; i++) {
            for (int j = 0; j < MAX_SIZE; j++) {
                if (moves[i][j] == 1) {
                    int score = get_score(game, i, j);
                    if (score > max_score) {
                        max_score = score;
                        max_move = i * MAX_SIZE + j;
                    }
                }
            }
        }
        if (max_move!= -1) {
            int target = game->board[max_move / MAX_SIZE][max_move % MAX_SIZE];
            if (target == 0) {
                game->board[max_move / MAX_SIZE][max_move % MAX_SIZE] = game->player;
                game->depth = MAX_DEPTH;
                return;
            } else if (target == 2) {
                game->depth = MAX_DEPTH;
                return;
            } else {
                game->board[max_move / MAX_SIZE][max_move % MAX_SIZE] = target;
                game->depth = MAX_DEPTH;
                return;
            }
        }
    }
}

int get_score(Game* game, int row, int col) {
    int score = 0;
    if (game->board[row][col] == 0) {
        score += 100;
    } else if (game->board[row][col] == game->player) {
        score += 100;
    } else if (game->board[row][col] == 2) {
        score += 100;
    } else if (game->board[row][col] == 1) {
        if (row == 0 || row == MAX_SIZE - 1 || col == 0 || col == MAX_SIZE - 1) {
            score += 100;
        } else if (row + col == 1 || row + col == MAX_SIZE - 1 || col - row == 1 || col - row == MAX_SIZE - 1) {
            score += 100;
        } else if (row - col == 1 || row - col == MAX_SIZE - 1 || col + row == 1 || col + row == MAX_SIZE - 1) {
            score += 100;
        }
    } else if (game->board[row][col] == 2) {
        if (row == 0 || row == MAX_SIZE - 1 || col == 0 || col == MAX_SIZE - 1) {
            score += 100;
        } else if (row + col == 1 || row + col == MAX_SIZE - 1 || col - row == 1 || col - row == MAX_SIZE - 1) {
            score += 100;
        } else if (row - col == 1 || row - col == MAX_SIZE - 1 || col + row == 1 || col + row == MAX_SIZE - 1) {
            score += 100;
        }
    }
    return score;
}

int main() {
    srand(time(NULL));
    Game* game = create_game();
    display_board(game);
    while (game->turn!= -1) {
        printf("Enter row and column (0-%d, 0-%d): ", MAX_SIZE - 1, MAX_SIZE - 1);
        int row, col;
        scanf("%d%d", &row, &col);
        move(game, row, col);
        display_board(game);
    }
    return 0;
}