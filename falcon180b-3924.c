//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 1000
#define THRESHOLD 3

typedef struct {
    int x;
    int y;
} Point;

void createBoard(int board[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            board[i][j] = -1;
        }
    }
}

void addDrop(int board[HEIGHT][WIDTH], Point p) {
    board[p.y][p.x] = 1;
}

int countDrops(int board[HEIGHT][WIDTH]) {
    int count = 0;
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(board[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int checkForPercolation(int board[HEIGHT][WIDTH]) {
    int bottom = HEIGHT - 1;
    for(int i = 0; i < WIDTH; i++) {
        if(board[bottom][i] == 1) {
            return 1;
        }
    }
    return 0;
}

void printBoard(int board[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    int board[HEIGHT][WIDTH];
    createBoard(board);

    int drops = 0;
    while(drops < DROPS) {
        Point p;
        p.x = rand() % WIDTH;
        p.y = rand() % HEIGHT;
        if(board[p.y][p.x] == -1) {
            addDrop(board, p);
            drops++;
        }
    }

    int percolations = 0;
    while(percolations < THRESHOLD) {
        Point p;
        p.x = rand() % WIDTH;
        p.y = rand() % HEIGHT;
        if(board[p.y][p.x] == -1) {
            addDrop(board, p);
            percolations = checkForPercolation(board);
        }
    }

    printf("Simulation complete!\n");
    printf("Drops: %d\n", countDrops(board));
    printf("Percolations: %d\n", percolations);

    return 0;
}