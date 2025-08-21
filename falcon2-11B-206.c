//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read maze from input
void readMaze(char maze[][20], int rows, int cols) {
    // Code to read maze from input
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%c", &maze[i][j]);
        }
    }
}

// Function to print maze
void printMaze(char maze[][20], int rows, int cols) {
    // Code to print maze
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find route through maze
void findRoute(char maze[][20], int rows, int cols, int startRow, int startCol, int endRow, int endCol) {
    // Code to find route through maze
    int visited[rows][cols];
    memset(visited, 0, sizeof(visited));

    int currentRow = startRow;
    int currentCol = startCol;

    while (currentRow!= endRow || currentCol!= endCol) {
        int nextRow = currentRow + 1;
        int nextCol = currentCol + 1;
        int diagRow = currentRow + 1;
        int diagCol = currentCol + 1;

        // Check if next cell is within bounds and not visited
        if (nextRow >= 0 && nextRow < rows && nextCol >= 0 && nextCol < cols && visited[nextRow][nextCol] == 0) {
            // Move to next cell
            currentRow = nextRow;
            currentCol = nextCol;

            // Mark current cell as visited
            visited[currentRow][currentCol] = 1;
        }

        // Check if diagonal cell is within bounds and not visited
        if (diagRow >= 0 && diagRow < rows && diagCol >= 0 && diagCol < cols && visited[diagRow][diagCol] == 0) {
            // Move to diagonal cell
            currentRow = diagRow;
            currentCol = diagCol;

            // Mark current cell as visited
            visited[currentRow][currentCol] = 1;
        }

        // Check if current cell is end cell
        if (currentRow == endRow && currentCol == endCol) {
            break;
        }
    }
}

// Main function
int main() {
    int rows, cols, startRow, startCol, endRow, endCol;
    char maze[20][20];

    printf("Enter number of rows: ");
    scanf("%d", &rows);
    printf("Enter number of columns: ");
    scanf("%d", &cols);

    printf("Enter start row: ");
    scanf("%d", &startRow);
    printf("Enter start column: ");
    scanf("%d", &startCol);
    printf("Enter end row: ");
    scanf("%d", &endRow);
    printf("Enter end column: ");
    scanf("%d", &endCol);

    readMaze(maze, rows, cols);
    printMaze(maze, rows, cols);
    printf("\n");

    findRoute(maze, rows, cols, startRow, startCol, endRow, endCol);

    printMaze(maze, rows, cols);

    return 0;
}