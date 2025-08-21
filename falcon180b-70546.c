//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 20
#define COLS 60
#define DENSITY 0.5

/* Initialize the game board */
void init_board(char board[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

/* Print the game board */
void print_board(char board[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

/* Count the number of live neighbors */
int count_neighbors(char board[ROWS][COLS], int x, int y) {
    int count = 0;
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && (x + i >= 0 && x + i < COLS && y + j >= 0 && y + j < ROWS)) {
                if(board[y + i][x + j] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

/* Update the game board */
void update_board(char board[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(board, i, j);
            if(neighbors == 3) {
                board[i][j] = 1;
            } else if(neighbors < 2) {
                board[i][j] = 0;
            } else if(neighbors > 3) {
                board[i][j] = 0;
            }
        }
    }
}

/* Main function */
int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    init_board(board);

    while(1) {
        print_board(board);
        update_board(board);
        usleep(100000);
    }

    return 0;
}