//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define EMPTY 0
#define OCCUPIED 1

typedef struct {
    int grid[SIZE][SIZE];
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = EMPTY;
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == EMPTY) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void occupyRandomCells(Percolation *p, int numberOfCells) {
    srand(time(NULL));
    while (numberOfCells > 0) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (p->grid[x][y] == EMPTY) {
            p->grid[x][y] = OCCUPIED;
            numberOfCells--;
        }
    }
}

int checkPercolation(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->grid[0][j] == OCCUPIED) {
            int found = 0;
            p->grid[0][j] = -1; // Mark as visited
            int stack[SIZE * SIZE][2];
            int top = -1;
            stack[++top][0] = 0;
            stack[top][1] = j;
            while (top != -1) {
                int x = stack[top][0];
                int y = stack[top--][1];

                if (x == SIZE - 1) {
                    found = 1;
                    break;
                }

                // Check neighbors
                int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                for (int d = 0; d < 4; d++) {
                    int nx = x + directions[d][0];
                    int ny = y + directions[d][1];

                    if (isValid(nx, ny) && p->grid[nx][ny] == OCCUPIED) {
                        stack[++top][0] = nx;
                        stack[top][1] = ny;
                        p->grid[nx][ny] = -1; // Mark as visited
                    }
                }
            }
            
            // Restore grid for next checks
            for (int r = 0; r < SIZE; r++) {
                for (int c = 0; c < SIZE; c++) {
                    if (p->grid[r][c] == -1) {
                        p->grid[r][c] = OCCUPIED;
                    }
                }
            }

            if (found) return 1;
        }
    }
    return 0;
}

void simulatePercolation() {
    Percolation p;
    initialize(&p);
    
    int numberOfCells = (SIZE * SIZE) / 5; // Occupy 20% cells
    occupyRandomCells(&p, numberOfCells);
    
    printf("Current grid after wasteland simulation:\n");
    printGrid(&p);
    
    if (checkPercolation(&p)) {
        printf("The system has FALLEN! Water has percolated through the ruins.\n");
    } else {
        printf("The system stands resilient! Water has not reached the depths.\n");
    }
}

int main() {
    printf("=== Post-Apocalyptic Percolation Simulator ===\n");
    simulatePercolation();
    return 0;
}