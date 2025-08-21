//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 10

char board[ROWS][COLS];
int player_x = 0, player_y = 0, score = 0;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
    board[0][0] = 'S';
}

void draw_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int check_win() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 'S') {
                return 1;
            }
        }
    }
    return 0;
}

void move_player(char direction) {
    switch (direction) {
        case 'w':
            if (player_y > 0 && board[player_y - 1][player_x] == '.') {
                player_y--;
            }
            break;
        case's':
            if (player_y < ROWS - 1 && board[player_y + 1][player_x] == '.') {
                player_y++;
            }
            break;
        case 'a':
            if (player_x > 0 && board[player_y][player_x - 1] == '.') {
                player_x--;
            }
            break;
        case 'd':
            if (player_x < COLS - 1 && board[player_y][player_x + 1] == '.') {
                player_x++;
            }
            break;
    }
    if (board[player_y][player_x] == '*') {
        score++;
        board[player_y][player_x] = '.';
    }
}

int main() {
    srand(time(NULL));
    init_board();
    draw_board();
    char input;
    while (1) {
        input = getchar();
        if (input == 'q') {
            break;
        }
        move_player(input);
        draw_board();
        if (check_win()) {
            printf("You won! Your score is %d\n", score);
            break;
        }
    }
    return 0;
}