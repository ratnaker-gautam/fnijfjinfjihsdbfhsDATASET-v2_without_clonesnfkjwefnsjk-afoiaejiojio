//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char symbol;
    int is_mine;
} Cell;

Cell board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].symbol = '.';
            board[i][j].is_mine = 0;
        }
    }
}

void plant_mines() {
    int i, j;
    int count = 0;
    while (count < NUM_MINES) {
        i = rand() % BOARD_SIZE;
        j = rand() % BOARD_SIZE;
        if (!board[i][j].is_mine) {
            board[i][j].is_mine = 1;
            board[i][j].symbol = '*';
            count++;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].symbol);
        }
        printf("\n");
    }
}

int check_win() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!board[i][j].is_mine) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    init_board();
    plant_mines();
    print_board();

    int game_over = 0;
    while (!game_over) {
        int x, y;
        printf("Enter the coordinates of the cell you want to reveal: ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) {
            if (board[x][y].is_mine) {
                printf("You hit a mine! Game over.\n");
                game_over = 1;
            } else {
                board[x][y].symbol = '.';
            }
        } else {
            printf("Invalid coordinates.\n");
        }
        print_board();
        if (check_win()) {
            printf("Congratulations! You won the game.\n");
            game_over = 1;
        }
    }

    return 0;
}