//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// A structure to represent a cell in the grid
typedef struct {
    int x;          // Row index
    int y;          // Column index
    int dist;      // Distance from source
} Cell;

// Function to check if a cell (x, y) is valid
bool isValid(int maze[ROW][COL], int visited[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 0 && !visited[x][y]);
}

// Function to find the shortest path using BFS
int bfs(int maze[ROW][COL], Cell start, Cell end) {
    // Define possible movements: right, left, down, up
    int rowMove[] = {0, 0, 1, -1};
    int colMove[] = {1, -1, 0, 0};
    
    int visited[ROW][COL] = {0};  // Visited cells
    visited[start.x][start.y] = 1;

    Cell queue[ROW * COL];  // The queue for BFS
    int front = 0, rear = 0; // Queue pointers

    // Enqueue the starting cell
    queue[rear++] = start;

    while (front < rear) {
        Cell curr = queue[front++];
        
        // If we reach the end cell, return the distance
        if (curr.x == end.x && curr.y == end.y) {
            return curr.dist;
        }

        // Explore all possible moves
        for (int i = 0; i < 4; i++) {
            int newX = curr.x + rowMove[i];
            int newY = curr.y + colMove[i];

            if (isValid(maze, visited, newX, newY)) {
                visited[newX][newY] = 1;
                
                // Enqueue the new cell with distance incremented by 1
                queue[rear++] = (Cell) {newX, newY, curr.dist + 1};
            }
        }
    }
    // If destination cannot be reached
    return INT_MAX;
}

// Function to print the maze
void printMaze(int maze[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (maze[i][j] == 1)
                printf("█");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int main() {
    // Example maze: 0's are paths, 1's are walls
    int maze[ROW][COL] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {1, 1, 0, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Start and end points for the path
    Cell start = {0, 0, 0};   // Starting point at (0,0)
    Cell end = {8, 9, 0};     // Ending point at (8,9)

    printMaze(maze);          // Show the maze to the curious eyes of the user

    int result = bfs(maze, start, end); // Run the BFS pathfinding algorithm

    // Check if a path was found
    if(result == INT_MAX)
        printf("No path found from start to end.\n");
    else
        printf("Shortest path from start to end is %d steps.\n", result);

    return 0;
}