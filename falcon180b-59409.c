//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_PLAYERS 2

int board[MAX_ROWS][MAX_COLS];
int num_players = NUM_PLAYERS;
int player_turns[NUM_PLAYERS] = {0};

void init_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void draw_board() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void play_turn(int player) {
    int row, col;
    do {
        row = rand() % MAX_ROWS;
        col = rand() % MAX_COLS;
    } while (board[row][col]!= 0);

    board[row][col] = player + 1;
    player_turns[player]++;
}

int count_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col]!= 0) {
        count++;
    }
    if (col > 0 && board[row][col - 1]!= 0) {
        count++;
    }
    if (row < MAX_ROWS - 1 && board[row + 1][col]!= 0) {
        count++;
    }
    if (col < MAX_COLS - 1 && board[row][col + 1]!= 0) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_board();

    int current_player = 0;
    while (1) {
        draw_board();
        printf("Player %d's turn\n", current_player + 1);
        play_turn(current_player);
        current_player = (current_player + 1) % num_players;

        int num_percolations = 0;
        for (int i = 0; i < num_players; i++) {
            num_percolations += player_turns[i];
        }
        if (num_percolations == MAX_ROWS * MAX_COLS) {
            printf("All players have percolated!\n");
            break;
        }
    }

    return 0;
}