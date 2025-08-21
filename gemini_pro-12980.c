//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 3
#define NUM_PLAYERS 2

char board[SIZE][SIZE];
int current_player;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void print_board() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int check_winner() {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            return current_player;
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
            return current_player;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return current_player;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return current_player;
    }

    return 0;
}

int minimax(int depth, int maximizing_player) {
    int best_score;
    if (maximizing_player) {
        best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    int score = minimax(depth + 1, 0);
                    board[i][j] = ' ';
                    if (score > best_score) {
                        best_score = score;
                    }
                }
            }
        }
    } else {
        best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    int score = minimax(depth + 1, 1);
                    board[i][j] = ' ';
                    if (score < best_score) {
                        best_score = score;
                    }
                }
            }
        }
    }

    if (check_winner() == 1) {
        return 10;
    } else if (check_winner() == 2) {
        return -10;
    } else if (depth == 9) {
        return 0;
    }

    return best_score;
}

void ai_move() {
    int best_move_score = -1000;
    int best_move_i, best_move_j;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                int score = minimax(0, 0);
                board[i][j] = ' ';
                if (score > best_move_score) {
                    best_move_score = score;
                    best_move_i = i;
                    best_move_j = j;
                }
            }
        }
    }

    board[best_move_i][best_move_j] = 'X';
}

void human_move() {
    int move_i, move_j;
    printf("Enter your move (row, column): ");
    scanf("%d %d", &move_i, &move_j);
    move_i--;
    move_j--;
    if (board[move_i][move_j] != ' ') {
        printf("Invalid move!\n");
        human_move();
    } else {
        board[move_i][move_j] = 'O';
    }
}

int main() {
    init_board();
    print_board();

    while (1) {
        if (current_player == 1) {
            ai_move();
        } else {
            human_move();
        }
        print_board();
        int winner = check_winner();
        if (winner == 1) {
            printf("Player 1 wins!\n");
            break;
        } else if (winner == 2) {
            printf("Player 2 wins!\n");
            break;
        } else if (winner == 0 && !strchr(" ", *board[0])) {
            printf("Tie!\n");
            break;
        }
        current_player = (current_player % NUM_PLAYERS) + 1;
    }

    return 0;
}