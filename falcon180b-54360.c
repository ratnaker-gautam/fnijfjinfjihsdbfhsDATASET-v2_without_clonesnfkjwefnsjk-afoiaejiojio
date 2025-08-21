//Falcon-180B DATASET v1.0 Category: Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10
#define NUM_PLAYERS 2

int board[BOARD_SIZE][BOARD_SIZE];
int mines[NUM_MINES][2];
int num_mines_left = NUM_MINES;
int num_players_left = NUM_PLAYERS;

void init_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void place_mines() {
    int i;
    for (i = 0; i < NUM_MINES; i++) {
        int x, y;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        } while (board[x][y] == 1);
        board[x][y] = 1;
        mines[i][0] = x;
        mines[i][1] = y;
    }
}

int reveal_cell(int x, int y) {
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return 0;
    }
    if (board[x][y] == 1) {
        printf("You hit a mine! Game over.\n");
        exit(0);
    }
    if (board[x][y] == 0) {
        printf("Empty cell.\n");
    } else {
        printf("Cell contains %d mines.\n", board[x][y]);
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init_board();
    place_mines();

    int player_num;
    for (player_num = 1; player_num <= NUM_PLAYERS; player_num++) {
        printf("Player %d's turn:\n", player_num);
        int x, y;
        while (1) {
            printf("Enter cell coordinates (0-%d 0-%d): ", BOARD_SIZE - 1, BOARD_SIZE - 1);
            scanf("%d %d", &x, &y);
            if (reveal_cell(x, y)) {
                break;
            }
        }
    }

    return 0;
}