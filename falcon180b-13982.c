//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int grid[20][20]; //create a 2D array to represent the grid
int num_iterations = 0;

void init() {
    int i, j;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if (grid[i][j] == 1) {
                grid[i][j] = 2;
                num_iterations++;
                if (num_iterations >= 1000) {
                    printf("Percolation occurs at iteration %d\n", num_iterations);
                    exit(0);
                }
            }
        }
    }
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            if (grid[i][j] == 0 && (rand() % 2) == 1) {
                grid[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    int choice;
    while (1) {
        printf("Enter 1 to percolate\n");
        printf("Enter 0 to exit\n");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        percolate();
    }
    return 0;
}