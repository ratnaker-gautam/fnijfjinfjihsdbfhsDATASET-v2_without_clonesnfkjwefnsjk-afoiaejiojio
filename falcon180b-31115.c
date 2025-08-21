//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 8
#define BOARD_SIZE 64

char board[BOARD_SIZE];
bool game_over;
int player_turn;

void init_board() {
    game_over = false;
    player_turn = 1;
    for (int i = 0; i < BOARD_SIZE; i += SIZE) {
        for (int j = 0; j < SIZE; j++) {
            board[i + j] = '.';
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c\n", board[i]);
    }
}

void move(int x, int y, int dx, int dy) {
    int new_x = x + dx;
    int new_y = y + dy;
    if (new_x >= 0 && new_x < SIZE && new_y >= 0 && new_y < SIZE && board[x + y * SIZE]!= '.' && board[new_x + new_y * SIZE] == '.') {
        board[x + y * SIZE] = '.';
        board[new_x + new_y * SIZE] = (player_turn == 1? 'X' : 'O');
        x = new_x;
        y = new_y;
        player_turn = (player_turn == 1? 2 : 1);
    } else {
        printf("Invalid move.\n");
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    board[x + y * SIZE] = 'X';
    init_board();
    while (!game_over) {
        print_board();
        int choice = 0;
        scanf("%d", &choice);
        move(x, y, -1, -1);
        move(x, y, 1, -1);
        move(x, y, 1, 0);
        move(x, y, 1, 1);
        move(x, y, 0, -1);
        move(x, y, 0, 1);
        move(x, y, -1, 0);
        move(x, y, -1, -1);
        x += SIZE / 2;
        y += SIZE / 2;
        if (x >= SIZE || x < 0 || y >= SIZE || y < 0) {
            printf("Game over. Player %d wins.\n", player_turn);
            game_over = true;
        }
    }
    return 0;
}