//Code Llama-13B DATASET v1.0 Category: Chess AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 3

int board[8][8];
int player = 1;

void init_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = 0;
        }
    }
}

int evaluate() {
    int score = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == player) {
                score++;
            } else if (board[i][j] == -player) {
                score--;
            }
        }
    }
    return score;
}

int minimax(int depth) {
    if (depth == MAX_DEPTH) {
        return evaluate();
    }

    int best_move = -1;
    int best_score = -1;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 0) {
                board[i][j] = player;
                int score = minimax(depth + 1);
                board[i][j] = 0;
                if (score > best_score) {
                    best_score = score;
                    best_move = i * 8 + j;
                }
            }
        }
    }
    return best_move;
}

void print_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c ", (board[i][j] == player) ? 'X' : ((board[i][j] == -player) ? 'O' : ' '));
        }
        printf("\n");
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        printf("Your move: ");
        int move;
        scanf("%d", &move);
        if (move < 0 || move > 63) {
            printf("Invalid move.\n");
            continue;
        }
        board[move / 8][move % 8] = player;
        player = -player;
        int score = minimax(0);
        printf("AI move: %d\n", minimax(0));
        printf("AI score: %d\n", score);
        if (score == 0) {
            printf("Draw.\n");
            break;
        } else if (score > 0) {
            printf("AI wins.\n");
            break;
        } else {
            printf("You win.\n");
            break;
        }
    }
    return 0;
}