//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <limits.h>

//Constants
#define ARRAY_SIZE 20
#define MIN_CONNECT_COUNT 5
#define MAX_PERCENTAGE_FULL 90

//Function prototypes
bool check_percolation(int grid[][ARRAY_SIZE], int n);

int main() {
    //Initialize random seed
    srand(time(NULL));

    //Initialize grid
    int grid[ARRAY_SIZE][ARRAY_SIZE] = {0};

    //Fill grid with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int j = 0; j < ARRAY_SIZE; j++) {
            grid[i][j] = rand() % 100 < MAX_PERCENTAGE_FULL ? 1 : 0;
        }
    }

    //Print grid
    printf("Initial grid:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int j = 0; j < ARRAY_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    //Check for percolation
    bool percolates = check_percolation(grid, ARRAY_SIZE);
        printf("Percolates: %s\n", percolates ? "yes" : "no");

    return 0;
}

//Check for percolation
bool check_percolation(int grid[][ARRAY_SIZE], int n) {
    //Initialize visited array
    bool visited[ARRAY_SIZE][ARRAY_SIZE] = {false};

    //Initialize queue
    int queue[ARRAY_SIZE * ARRAY_SIZE][2];
    int head = 0;
    int tail = 0;

    //Enqueue top row
    for (int i = 0; i < n; i++) {
        if (grid[0][i] == 1) {
            queue[tail][0] = 0;
            queue[tail][1] = i;
            tail++;
        }
    }

    //BFS
    while (head != tail) {
        //Dequeue
        int x = queue[head][0];
        int y = queue[head][1];
        head++;

        //Mark as visited
        visited[x][y] = true;

        //Check if we have reached the bottom row
        if (x == n - 1) {
            return true;
        }

        //Check neighbors
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                //Check if neighbor is valid
                if (x + i >= 0 && x + i < n && y + j >= 0 && y + j < n && !visited[x + i][y + j] && grid[x + i][y + j] == 1) {
                    //Enqueue neighbor
                    queue[tail][0] = x + i;
                    queue[tail][1] = y + j;
                    tail++;
                }
            }
        }
    }

    //No path found
    return false;
}