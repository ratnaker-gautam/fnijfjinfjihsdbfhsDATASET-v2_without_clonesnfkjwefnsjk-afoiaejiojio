//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int x;
    int y;
} position_t;

typedef struct {
    position_t location;
    int value;
} cell_t;

cell_t cells[ROWS][COLS];

void init_game() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            cells[i][j].location.x = i * 10;
            cells[i][j].location.y = j * 10;
            cells[i][j].value = 0;
        }
    }
}

void print_game_state() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", cells[i][j].value);
        }
        printf("\n");
    }
}

void move_cell(int row, int col, int direction) {
    int new_x, new_y;

    switch (direction) {
        case 1: // up
            new_y = row - 1;
            break;
        case 2: // right
            new_x = col + 1;
            break;
        case 3: // down
            new_y = row + 1;
            break;
        case 4: // left
            new_x = col - 1;
            break;
        default:
            return;
    }

    if (new_x < 0 || new_x >= COLS || new_y < 0 || new_y >= ROWS) {
        return;
    }

    cells[new_y][new_x].value = cells[row][col].value;
    cells[row][col].value = 0;
}

void check_win() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (cells[i][j].value == cells[i][j].location.x * 10 + cells[i][j].location.y) {
                printf("Game Over! You won!\n");
                return;
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (cells[i][j].value == 0) {
                printf("Game Over! You lost.\n");
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (1) {
        print_game_state();

        int move = getchar();

        if (move == '\n') {
            continue;
        }

        int row = move / 10;
        int col = move % 10;

        move_cell(row, col, move % 10);

        check_win();
    }

    return 0;
}