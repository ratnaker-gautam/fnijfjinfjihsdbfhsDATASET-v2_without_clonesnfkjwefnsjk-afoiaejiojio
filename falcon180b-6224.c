//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>

#define WIDTH 50
#define HEIGHT 50

void init(char board[HEIGHT][WIDTH]) {
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(char board[HEIGHT][WIDTH]) {
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            if(board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int countNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for(int i=-1;i<=1;i++) {
        for(int j=-1;j<=1;j++) {
            if((i!= 0 || j!= 0) && board[(y+i)%HEIGHT][(x+j)%WIDTH] == 1) {
                count++;
            }
        }
    }
    return count;
}

void updateBoard(char board[HEIGHT][WIDTH]) {
    char newBoard[HEIGHT][WIDTH];
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            int neighbors = countNeighbors(board, i, j);
            if(neighbors == 2 || neighbors == 3) {
                newBoard[i][j] = 1;
            } else if(neighbors > 3) {
                newBoard[i][j] = 0;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH];
    init(board);
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    board[y][x] = 1;
    int iterations = 0;
    while(iterations < 100) {
        printBoard(board);
        updateBoard(board);
        iterations++;
        usleep(100000);
    }
    return 0;
}