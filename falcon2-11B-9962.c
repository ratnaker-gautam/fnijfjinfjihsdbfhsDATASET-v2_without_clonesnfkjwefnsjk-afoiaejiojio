//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ROWS 8
#define MAX_COLS 8
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[MAX_ROWS][MAX_COLS];
    int move_count;
} game;

typedef enum {
    WHITE_WIN,
    BLACK_WIN,
    DRAW,
    IN_PROGRESS
} result;

int check_winner(game* game_ptr) {
    int i, j;
    int col_count[8];
    bool check[8];

    // Check for horizontal wins
    for (i = 0; i < MAX_ROWS; i++) {
        col_count[i] = 0;
        check[i] = false;
        for (j = 0; j < MAX_COLS; j++) {
            if (game_ptr->board[i][j] == WHITE && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[i][j] == BLACK && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[i][j] == WHITE && col_count[i] == 4) {
                check[i] = true;
            } else if (game_ptr->board[i][j] == BLACK && col_count[i] == 4) {
                check[i] = true;
            }
        }
    }

    // Check for vertical wins
    for (i = 0; i < MAX_COLS; i++) {
        col_count[i] = 0;
        check[i] = false;
        for (j = 0; j < MAX_ROWS; j++) {
            if (game_ptr->board[j][i] == WHITE && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[j][i] == BLACK && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[j][i] == WHITE && col_count[i] == 4) {
                check[i] = true;
            } else if (game_ptr->board[j][i] == BLACK && col_count[i] == 4) {
                check[i] = true;
            }
        }
    }

    // Check for diagonal wins
    for (i = 0; i < MAX_ROWS; i++) {
        col_count[i] = 0;
        check[i] = false;
        for (j = 0; j < MAX_COLS; j++) {
            if (game_ptr->board[i][j] == WHITE && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[i][j] == BLACK && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[i][j] == WHITE && col_count[i] == 4) {
                check[i] = true;
            } else if (game_ptr->board[i][j] == BLACK && col_count[i] == 4) {
                check[i] = true;
            }
        }
    }

    for (i = 0; i < MAX_ROWS; i++) {
        col_count[i] = 0;
        check[i] = false;
        for (j = 0; j < MAX_COLS; j++) {
            if (game_ptr->board[i][j] == WHITE && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[i][j] == BLACK && col_count[i] == 0) {
                col_count[i] = 1;
                check[i] = true;
            } else if (game_ptr->board[i][j] == WHITE && col_count[i] == 4) {
                check[i] = true;
            } else if (game_ptr->board[i][j] == BLACK && col_count[i] == 4) {
                check[i] = true;
            }
        }
    }

    if (check[0] || check[1] || check[2] || check[3] || check[4] || check[5] || check[6] || check[7]) {
        return (result)WHITE_WIN;
    } else if (check[0] || check[1] || check[2] || check[3] || check[4] || check[5] || check[6] || check[7]) {
        return (result)BLACK_WIN;
    } else if (game_ptr->move_count == 0 && check[0] && check[1] && check[2] && check[3] && check[4] && check[5] && check[6] && check[7]) {
        return (result)DRAW;
    } else {
        return (result)IN_PROGRESS;
    }
}

int choose_random_move(game* game_ptr) {
    int i, j;
    int row = rand() % MAX_ROWS;
    int col = rand() % MAX_COLS;

    if (game_ptr->board[row][col]!= '*') {
        game_ptr->board[row][col] = WHITE;
        game_ptr->move_count++;
        return row * MAX_COLS + col;
    } else {
        return -1;
    }
}

void display_board(game* game_ptr) {
    int i, j;
    printf("    a   b   c   d   e   f   g   h\n");
    for (i = 0; i < MAX_ROWS; i++) {
        printf("%2d", i + 1);
        for (j = 0; j < MAX_COLS; j++) {
            printf("%2c", game_ptr->board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    game game_instance;

    while (true) {
        printf("Welcome to Retro Chess AI!\n");
        display_board(&game_instance);

        int move = -1;
        while (move == -1) {
            printf("Player 1, enter your move (row*8+col):\n");
            int row, col;
            scanf("%d%d", &row, &col);
            move = row * MAX_COLS + col;
        }

        if (move >= 0) {
            game_instance.board[move / MAX_COLS][move % MAX_COLS] = WHITE;
            game_instance.move_count++;
            display_board(&game_instance);
        }

        if (check_winner(&game_instance)!= IN_PROGRESS) {
            printf("%c wins!\n", (result)check_winner(&game_instance) == WHITE? 'W' : 'B');
            break;
        }

        move = choose_random_move(&game_instance);
        if (move!= -1) {
            game_instance.board[move / MAX_COLS][move % MAX_COLS] = BLACK;
            game_instance.move_count++;
            display_board(&game_instance);
        }
    }

    printf("Game over!\n");
    return 0;
}