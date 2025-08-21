//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

char board[3][3];
int moves_count = 0;

void initialize_board() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
    moves_count = 0;
}

void print_board() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int check_winner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return board[0][i];
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2];
    return EMPTY;
}

int minimax(int depth, int is_ai_turn) {
    int winner = check_winner();
    if (winner == AI) return 10 - depth;
    if (winner == PLAYER) return depth - 10;
    if (moves_count == 9) return 0;

    int best_score = is_ai_turn ? -1000 : 1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = is_ai_turn ? AI : PLAYER;
                moves_count++;
                int score = minimax(depth + 1, !is_ai_turn);
                board[i][j] = EMPTY;
                moves_count--;
                if (is_ai_turn) {
                    best_score = score > best_score ? score : best_score;
                } else {
                    best_score = score < best_score ? score : best_score;
                }
            }
        }
    }
    return best_score;
}

void ai_move() {
    int best_move_row = -1, best_move_col = -1;
    int best_score = -1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                moves_count++;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                moves_count--;
                if (score > best_score) {
                    best_score = score;
                    best_move_row = i;
                    best_move_col = j;
                }
            }
        }
    }
    board[best_move_row][best_move_col] = AI;
    moves_count++;
}

void player_move() {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            moves_count++;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    initialize_board();
    printf("Welcome to Tic Tac Toe!\n");
    while (1) {
        print_board();
        if (moves_count % 2 == 0) {
            player_move();
        } else {
            ai_move();
        }
        int winner = check_winner();
        if (winner != EMPTY) {
            print_board();
            printf("%c wins!\n", winner);
            break;
        } 
        if (moves_count == 9) {
            print_board();
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}