//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10

typedef struct {
    char name[20];
    int score;
} player_t;

player_t players[TABLE_ROWS][TABLE_COLS] = {{
    "Alice", 0,
    "Bob", 0,
    "Charlie", 0,
    "David", 0,
    "Eve", 0,
    "Frank", 0,
    "George", 0,
    "Helen", 0,
    "Ivan", 0
}};

void init_game() {
    srand(time(NULL));
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            players[i][j].score = rand() % 10;
        }
    }
}

void print_game_state() {
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            printf("%d ", players[i][j].score);
        }
        printf("\n");
    }
}

void make_move(int row, int col) {
    int target_row = row + rand() % 2 - 1;
    int target_col = col + rand() % 2 - 1;
    players[target_row][target_col].score += players[row][col].score;
    players[row][col].score = 0;
}

int main() {
    init_game();

    while (1) {
        print_game_state();

        int move_row, move_col;
        scanf("%d%d", &move_row, &move_col);

        make_move(move_row, move_col);

        if (players[0][0].score == TABLE_ROWS * TABLE_COLS) {
            break;
        }
    }

    return 0;
}