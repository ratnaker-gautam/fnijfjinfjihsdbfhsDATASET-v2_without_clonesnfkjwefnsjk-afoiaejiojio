//Falcon-180B DATASET v1.0 Category: Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_MINES 10

char grid[SIZE][SIZE];
int num_mines = 0;

void init_grid(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = '-';
        }
    }
}

void place_mine(int x, int y) {
    grid[x][y] = '*';
    num_mines++;
}

void place_mines(void) {
    int i;
    for (i = 0; i < NUM_MINES; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] == '*');
        place_mine(x, y);
    }
}

void print_grid(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int check_win(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == '*') {
                return 0;
            }
        }
    }
    return 1;
}

int main(void) {
    srand(time(NULL));
    init_grid();
    place_mines();
    int game_over = 0;
    while (!game_over) {
        int x, y;
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
            if (grid[x][y] == '*') {
                printf("You hit a mine! Game over.\n");
                game_over = 1;
            } else if (grid[x][y] == '-') {
                grid[x][y] = '.';
            } else {
                printf("You already revealed this tile.\n");
            }
        } else {
            printf("Invalid move.\n");
        }
        if (check_win()) {
            printf("Congratulations! You won!\n");
            game_over = 1;
        }
        print_grid();
    }
    return 0;
}