//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int board[20][20]; // initialize board with random values
void initBoard() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            board[i][j] = rand() % 2; // random value of 0 or 1
        }
    }
}

void printBoard() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[20][20]; // create a new board to store the next generation

    // iterate through each cell and count the number of live neighbors
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            int liveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((board[(i+k) % 20][(j+l) % 20] == 1) && (k!= 0 || l!= 0)) {
                        liveNeighbors++;
                    }
                }
            }
            // rules of the Game of Life
            if (board[i][j] == 1 && (liveNeighbors == 2 || liveNeighbors == 3)) {
                newBoard[i][j] = 1;
            }
            else if (board[i][j] == 0 && liveNeighbors == 3) {
                newBoard[i][j] = 1;
            }
            else {
                newBoard[i][j] = 0;
            }
        }
    }

    // copy the new board to the original board
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator with the current time
    initBoard(); // initialize the board with random values
    int generation = 0;

    while (1) {
        system("clear"); // clear the console
        printBoard(); // print the current board
        nextGeneration(); // calculate the next generation
        generation++;
        printf("Generation %d\n", generation);
        usleep(500000); // pause for a short period of time to slow down the simulation
    }

    return 0;
}