//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

int board[SIZE][SIZE];
int player;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else if (board[i][j] == 1) {
                printf("X");
            } else {
                printf("O");
            }
        }
        printf("\n");
    }
}

int check_winner() {
    // check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] != 0 && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // check columns
    for (int i = 0; i < SIZE; i++) {
        if (board[0][i] != 0 && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // check diagonals
    if (board[0][0] != 0 && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != 0 && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // no winner yet
    return 0;
}

int minimax(int depth, int maximizing_player) {
    // check if someone has won
    int winner = check_winner();
    if (winner != 0) {
        return winner;
    }

    // check if draw
    int draw = 1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                draw = 0;
            }
        }
    }
    if (draw) {
        return 0;
    }

    // get all possible moves
    int possible_moves[SIZE * SIZE];
    int num_possible_moves = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                possible_moves[num_possible_moves++] = i * SIZE + j;
            }
        }
    }

    // evaluate each possible move
    int best_score;
    if (maximizing_player) {
        best_score = -1000;
        for (int i = 0; i < num_possible_moves; i++) {
            int move = possible_moves[i];
            board[move / SIZE][move % SIZE] = player;
            int score = minimax(depth + 1, !maximizing_player);
            board[move / SIZE][move % SIZE] = 0;
            if (score > best_score) {
                best_score = score;
            }
        }
    } else {
        best_score = 1000;
        for (int i = 0; i < num_possible_moves; i++) {
            int move = possible_moves[i];
            board[move / SIZE][move % SIZE] = 3 - player;
            int score = minimax(depth + 1, !maximizing_player);
            board[move / SIZE][move % SIZE] = 0;
            if (score < best_score) {
                best_score = score;
            }
        }
    }

    return best_score;
}

int get_best_move() {
    int best_move = -1;
    int best_score = -1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                board[i][j] = player;
                int score = minimax(0, !player);
                board[i][j] = 0;
                if (score > best_score) {
                    best_score = score;
                    best_move = i * SIZE + j;
                }
            }
        }
    }
    return best_move;
}

int main() {
    init_board();

    while (1) {
        // print board
        print_board();

        // get player move
        int move;
        do {
            printf("Enter your move (1-9): ");
            scanf("%d", &move);
        } while (move < 1 || move > 9 || board[(move - 1) / SIZE][(move - 1) % SIZE] != 0);

        board[(move - 1) / SIZE][(move - 1) % SIZE] = player;

        // check if player has won
        int winner = check_winner();
        if (winner == player) {
            printf("You win!\n");
            break;
        } else if (winner != 0) {
            printf("You lose!\n");
            break;
        }

        // get AI move
        move = get_best_move();
        board[move / SIZE][move % SIZE] = 3 - player;

        // check if AI has won
        winner = check_winner();
        if (winner == 3 - player) {
            printf("You lose!\n");
            break;
        } else if (winner != 0) {
            printf("Draw!\n");
            break;
        }

        // switch players
        player = 3 - player;
    }

    return 0;
}