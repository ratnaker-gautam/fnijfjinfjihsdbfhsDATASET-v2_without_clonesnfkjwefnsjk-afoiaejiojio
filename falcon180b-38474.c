//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 50

// Function to initialize the board with random live cells
void initBoard(char board[SIZE][SIZE]) {
    srand(time(0));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = rand()%2;
        }
    }
}

// Function to print the current state of the board
void printBoard(char board[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(board[i][j] == 1)
                printf("* ");
            else
                printf("- ");
        }
        printf("\n");
    }
}

// Function to count the live neighbors of a cell
int countLiveNeighbors(char board[SIZE][SIZE], int x, int y) {
    int count = 0;
    for(int i=-1; i<=1; i++) {
        for(int j=-1; j<=1; j++) {
            if((i+x)>=0 && (i+x)<SIZE && (j+y)>=0 && (j+y)<SIZE) {
                if(board[(i+x)/2][(j+y)/2] == 1)
                    count++;
            }
        }
    }
    return count;
}

// Function to update the board based on the rules of the game
void updateBoard(char board[SIZE][SIZE]) {
    char newBoard[SIZE][SIZE];
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            int liveNeighbors = countLiveNeighbors(board, i, j);
            if(board[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3))
                newBoard[i][j] = 0;
            else if(board[i][j] == 0 && liveNeighbors == 3)
                newBoard[i][j] = 1;
            else
                newBoard[i][j] = board[i][j];
        }
    }
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Function to run the game for a specified number of generations
void gameOfLife(char board[SIZE][SIZE], int generations) {
    for(int i=0; i<generations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    char board[SIZE][SIZE];
    initBoard(board);
    gameOfLife(board, 10);
    return 0;
}