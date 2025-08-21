//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define EMPTY 0
#define BLOCKED 1
#define OPEN 2

typedef struct {
    int grid[SIZE][SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = EMPTY; // Start with an empty grid
        }
    }
}

void printGrid(Percolation *p) {
    printf("Current Grid State:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == EMPTY) {
                printf(".");
            } else if (p->grid[i][j] == BLOCKED) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generateRandomGrid(Percolation *p, int numberOfBlocked) {
    int count = 0;
    while (count < numberOfBlocked) {
        int i = rand() % SIZE;
        int j = rand() % SIZE;
        if (p->grid[i][j] == EMPTY) {
            p->grid[i][j] = BLOCKED;
            count++;
        }
    }
}

int isOpen(int x, int y, Percolation *p) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && p->grid[x][y] == EMPTY);
}

int percolates(Percolation *p) {
    // Use DFS to check if there is a path from the top row to the bottom row
    for (int j = 0; j < SIZE; j++) {
        if (isOpen(0, j, p)) {
            int visited[SIZE][SIZE] = {0};
            int stack[SIZE * SIZE][2];
            int top = -1;

            stack[++top][0] = 0; // Start from the first row
            stack[top][1] = j;

            while (top >= 0) {
                int x = stack[top][0];
                int y = stack[top][1];
                top--; // Pop the stack

                if (x == SIZE - 1) {
                    return 1; // Reached the bottom
                }

                visited[x][y] = 1;

                int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // Down, Right, Up, Left
                for (int d = 0; d < 4; d++) {
                    int newX = x + directions[d][0];
                    int newY = y + directions[d][1];
                    if (isOpen(newX, newY, p) && !visited[newX][newY]) {
                        stack[++top][0] = newX;
                        stack[top][1] = newY;
                    }
                }
            }
        }
    }
    return 0; // Did not reach the bottom
}

void gameLoop() {
    Percolation p;
    initializeGrid(&p);
    
    srand(time(NULL)); // Seed the random number generator
    int numberOfBlocked;
    
    printf("Enter the number of blocked sites (max %d): ", SIZE * SIZE);
    scanf("%d", &numberOfBlocked);
    
    if (numberOfBlocked < 0 || numberOfBlocked > SIZE * SIZE) {
        printf("Invalid number of blocked sites!\n");
        return;
    }
    
    generateRandomGrid(&p, numberOfBlocked);
    printGrid(&p);
    
    if (percolates(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
}

int main() {
    printf("Welcome to the Retro Percolation Simulator!\n");
    while (1) {
        gameLoop();
        char choice;
        printf("Do you want to run another simulation? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y') {
            break;
        }
    }
    printf("Thank you for playing!\n");
    return 0;
}