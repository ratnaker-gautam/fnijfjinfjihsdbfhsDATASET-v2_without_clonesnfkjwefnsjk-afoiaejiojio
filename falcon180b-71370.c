//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 50
#define HEIGHT 30

void print_board(int board[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            int live_neighbors = 0;
            if(i > 0 && board[i - 1][j] == 1) {
                live_neighbors++;
            }
            if(i < HEIGHT - 1 && board[i + 1][j] == 1) {
                live_neighbors++;
            }
            if(j > 0 && board[i][j - 1] == 1) {
                live_neighbors++;
            }
            if(j < WIDTH - 1 && board[i][j + 1] == 1) {
                live_neighbors++;
            }
            if(live_neighbors == 3) {
                new_board[i][j] = 1;
            } else if(live_neighbors == 2 && board[i][j] == 1) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(0));
    int board[HEIGHT][WIDTH];
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
    int generation = 0;
    while(1) {
        print_board(board);
        printf("\nGeneration: %d", generation);
        next_generation(board);
        generation++;
        usleep(100000);
    }
    return 0;
}