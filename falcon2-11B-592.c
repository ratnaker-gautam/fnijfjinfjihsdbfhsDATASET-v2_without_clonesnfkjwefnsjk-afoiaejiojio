//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PLAYER 1
#define COMPUTER 2
#define EMPTY 0

#define ROWS 3
#define COLS 3

void print_board(int board[ROWS][COLS]);
void make_move(int board[ROWS][COLS], int player, int row, int col);
int check_win(int board[ROWS][COLS]);
int minimax(int board[ROWS][COLS], int player, int depth);

int main() {
    srand(time(NULL));

    int board[ROWS][COLS] = {
        {0,0,0},
        {0,0,0},
        {0,0,0},
    };

    int player = PLAYER;
    int depth = 0;

    while (1) {
        print_board(board);
        printf("Player %d's turn\n", player);
        int row = 0, col = 0;
        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            row = 0;
            col = 0;
        } else if (choice == 2) {
            row = 1;
            col = 0;
        } else if (choice == 3) {
            row = 0;
            col = 1;
        } else if (choice == 4) {
            row = 1;
            col = 1;
        } else if (choice == 5) {
            row = 2;
            col = 0;
        } else if (choice == 6) {
            row = 0;
            col = 2;
        } else if (choice == 7) {
            row = 1;
            col = 2;
        } else if (choice == 8) {
            row = 2;
            col = 2;
        } else {
            printf("Invalid choice\n");
            continue;
        }

        make_move(board, player, row, col);

        depth++;

        if (check_win(board) == player) {
            printf("Player %d wins!\n", player);
            break;
        } else if (depth == 4) {
            printf("Game over, it's a draw!\n");
            break;
        } else if (player == PLAYER) {
            int move = minimax(board, COMPUTER, depth);
            row = move % COLS;
            col = move / COLS;

            make_move(board, COMPUTER, row, col);

            player = COMPUTER;
        } else {
            player = PLAYER;
        }
    }

    return 0;
}

void print_board(int board[ROWS][COLS]) {
    printf("---------\n");
    for (int i = 0; i < ROWS; i++) {
        printf("%c", 'A' + i);
        for (int j = 0; j < COLS; j++) {
            printf(" %d ", board[i][j]);
        }
        printf("\n");
    }
    printf("---------\n");
}

void make_move(int board[ROWS][COLS], int player, int row, int col) {
    board[row][col] = player;
}

int check_win(int board[ROWS][COLS]) {
    int win = 0;

    if (board[0][0] == board[0][1] && board[0][1] == board[0][2] && board[0][2]!= EMPTY) {
        win = board[0][0];
    } else if (board[1][0] == board[1][1] && board[1][1] == board[1][2] && board[1][2]!= EMPTY) {
        win = board[1][0];
    } else if (board[2][0] == board[2][1] && board[2][1] == board[2][2] && board[2][2]!= EMPTY) {
        win = board[2][0];
    } else if (board[0][0] == board[1][0] && board[1][0] == board[2][0] && board[2][0]!= EMPTY) {
        win = board[0][0];
    } else if (board[0][1] == board[1][1] && board[1][1] == board[2][1] && board[2][1]!= EMPTY) {
        win = board[0][1];
    } else if (board[0][2] == board[1][2] && board[1][2] == board[2][2] && board[2][2]!= EMPTY) {
        win = board[0][2];
    }

    return win;
}

int minimax(int board[ROWS][COLS], int player, int depth) {
    int win = 0;
    int move = 0;
    int score;

    if (check_win(board) == player) {
        win = 1;
    } else if (check_win(board) == -player) {
        win = -1;
    } else {
        win = 0;
    }

    if (depth == 4) {
        score = 0;
    } else {
        score = -100;
    }

    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            if (board[j][i] == EMPTY) {
                board[j][i] = player;
                move = i;
                score = minimax(board, -player, depth + 1);
                board[j][i] = EMPTY;

                if (player == COMPUTER) {
                    score = score + 1;
                }

                if (score > score) {
                    score = score;
                    move = i;
                }
            }
        }
    }

    return move;
}