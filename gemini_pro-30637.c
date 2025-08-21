//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define X 'X'
#define O 'O'
#define EMPTY ' '

typedef struct {
    char board[3][3];
    char next_player;
    int score;
} GameState;

GameState new_game();
void print_board(GameState gs);
int check_winner(GameState gs);
int minimax(GameState gs, int depth, int alpha, int beta, char player);
void make_move(GameState *gs, int row, int col);
int evaluate(GameState gs);

int main() {
    GameState gs = new_game();
    print_board(gs);

    while (1) {
        int row, col;
        printf("Enter your move (row, col): ");
        scanf("%d %d", &row, &col);

        if (row < 0 || row > 2 || col < 0 || col > 2 || gs.board[row][col] != EMPTY) {
            printf("Invalid move!\n");
            continue;
        }

        make_move(&gs, row, col);
        print_board(gs);

        int winner = check_winner(gs);
        if (winner != 0) {
            if (winner == X) {
                printf("You win!\n");
            } else if (winner == O) {
                printf("AI wins!\n");
            } else {
                printf("Tie!\n");
            }
            break;
        }

        int best_move = minimax(gs, 0, -100, 100, O);
        int best_row = best_move / 3;
        int best_col = best_move % 3;

        make_move(&gs, best_row, best_col);
        print_board(gs);

        winner = check_winner(gs);
        if (winner != 0) {
            if (winner == X) {
                printf("You win!\n");
            } else if (winner == O) {
                printf("AI wins!\n");
            } else {
                printf("Tie!\n");
            }
            break;
        }
    }

    return 0;
}

GameState new_game() {
    GameState gs;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            gs.board[i][j] = EMPTY;
        }
    }

    gs.next_player = X;
    gs.score = 0;

    return gs;
}

void print_board(GameState gs) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", gs.board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int check_winner(GameState gs) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (gs.board[i][0] != EMPTY && gs.board[i][0] == gs.board[i][1] && gs.board[i][1] == gs.board[i][2]) {
            return gs.board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (gs.board[0][j] != EMPTY && gs.board[0][j] == gs.board[1][j] && gs.board[1][j] == gs.board[2][j]) {
            return gs.board[0][j];
        }
    }

    // Check diagonals
    if (gs.board[0][0] != EMPTY && gs.board[0][0] == gs.board[1][1] && gs.board[1][1] == gs.board[2][2]) {
        return gs.board[0][0];
    }
    if (gs.board[0][2] != EMPTY && gs.board[0][2] == gs.board[1][1] && gs.board[1][1] == gs.board[2][0]) {
        return gs.board[0][2];
    }

    // No winner yet
    return 0;
}

int minimax(GameState gs, int depth, int alpha, int beta, char player) {
    int winner = check_winner(gs);
    if (winner != 0) {
        if (winner == X) {
            return -1;
        } else if (winner == O) {
            return 1;
        } else {
            return 0;
        }
    }

    if (depth == 0) {
        return evaluate(gs);
    }

    int best_move = -1;
    int best_score = -100;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (gs.board[i][j] == EMPTY) {
                GameState new_gs = gs;
                make_move(&new_gs, i, j);

                int score = minimax(new_gs, depth - 1, alpha, beta, player == X ? O : X);

                if (player == X) {
                    if (score > best_score) {
                        best_score = score;
                        best_move = i * 3 + j;
                    }
                    alpha = alpha < best_score ? best_score : alpha;
                } else {
                    if (score < best_score) {
                        best_score = score;
                        best_move = i * 3 + j;
                    }
                    beta = beta > best_score ? best_score : beta;
                }

                if (alpha >= beta) {
                    break;
                }
            }
        }
    }

    return best_move;
}

void make_move(GameState *gs, int row, int col) {
    gs->board[row][col] = gs->next_player;
    gs->next_player = gs->next_player == X ? O : X;
}

int evaluate(GameState gs) {
    int score = 0;

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (gs.board[i][0] != EMPTY && gs.board[i][0] == gs.board[i][1] && gs.board[i][1] == gs.board[i][2]) {
            if (gs.board[i][0] == X) {
                score += 10;
            } else if (gs.board[i][0] == O) {
                score -= 10;
            }
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (gs.board[0][j] != EMPTY && gs.board[0][j] == gs.board[1][j] && gs.board[1][j] == gs.board[2][j]) {
            if (gs.board[0][j] == X) {
                score += 10;
            } else if (gs.board[0][j] == O) {
                score -= 10;
            }
        }
    }

    // Check diagonals
    if (gs.board[0][0] != EMPTY && gs.board[0][0] == gs.board[1][1] && gs.board[1][1] == gs.board[2][2]) {
        if (gs.board[0][0] == X) {
            score += 10;
        } else if (gs.board[0][0] == O) {
            score -= 10;
        }
    }
    if (gs.board[0][2] != EMPTY && gs.board[0][2] == gs.board[1][1] && gs.board[1][1] == gs.board[2][0]) {
        if (gs.board[0][2] == X) {
            score += 10;
        } else if (gs.board[0][2] == O) {
            score -= 10;
        }
    }

    return score;
}