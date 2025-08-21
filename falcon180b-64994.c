//Falcon-180B DATASET v1.0 Category: Educational ; Style: surprised
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

// Function to generate random maze
void generateMaze(char maze[10][10]) {
    int i, j;
    for(i=0; i<10; i++) {
        for(j=0; j<10; j++) {
            maze[i][j] = rand() % 2; // 0 for wall, 1 for path
        }
    }

    // Set start and end points
    maze[0][0] = 1;
    maze[9][9] = 1;
}

// Function to print maze
void printMaze(char maze[10][10]) {
    int i, j;
    for(i=0; i<10; i++) {
        for(j=0; j<10; j++) {
            if(maze[i][j] == 0) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to solve maze using depth-first search algorithm
void solveMaze(char maze[10][10], int x, int y) {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int i, j;

    // Mark current cell as visited
    maze[x][y] = 2;

    // Check if we have reached the end
    if(x == 9 && y == 9) {
        printf("Congratulations! You have solved the maze.\n");
        return;
    }

    // Try all possible directions
    for(i=0; i<4; i++) {
        int nx = x + dir[i][0];
        int ny = y + dir[i][1];

        // Check if direction is valid
        if(nx >= 0 && nx < 10 && ny >= 0 && ny < 10 && maze[nx][ny] == 1) {
            // Move to next cell
            solveMaze(maze, nx, ny);
            return;
        }
    }

    // Backtrack if no valid direction found
    maze[x][y] = 1;
}

int main() {
    srand(time(0)); // Seed random number generator with current time

    char maze[10][10];
    generateMaze(maze);
    printMaze(maze);

    int x = 0, y = 0;
    while(maze[x][y] == 0) {
        printf("Enter starting position (row and column): ");
        scanf("%d%d", &x, &y);
    }

    solveMaze(maze, x, y);

    return 0;
}