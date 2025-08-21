//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX 10
#define PATH '1'
#define WALL '0'
#define VISITED '2'

// Directions for Up, Down, Left, Right movements
int row_dir[] = { -1, 1, 0, 0 };
int col_dir[] = { 0, 0, -1, 1 };

char maze[MAX][MAX];
int visited[MAX][MAX];
int rows, cols;

void printMaze() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void initializeMaze() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            visited[i][j] = 0; // Initialize all cells as unvisited
        }
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < rows && y >= 0 && y < cols && maze[x][y] == PATH && !visited[x][y]);
}

int pathfind(int x, int y, int dest_x, int dest_y) {
    if (x == dest_x && y == dest_y) {
        printf("Path found to destination (%d, %d)\n", dest_x, dest_y);
        return 1;
    }

    // Check if position is safe to move
    if (isSafe(x, y)) {
        // Mark cell as visited
        visited[x][y] = 1;

        // Explore in all four directions
        for (int i = 0; i < 4; i++) {
            if (pathfind(x + row_dir[i], y + col_dir[i], dest_x, dest_y)) {
                return 1; // Path found
            }
        }

        // Unmark this cell as visited (backtracking)
        visited[x][y] = 0;
    }

    return 0; // No path found
}

int main() {
    // Sample maze initialization
    rows = 5; 
    cols = 5;
    
    // Constructing the maze, '1' = path, '0' = wall
    char tempMaze[5][5] = {
        {PATH, WALL, PATH, PATH, PATH},
        {PATH, WALL, WALL,  WALL, PATH},
        {PATH, PATH, PATH, WALL, PATH},
        {WALL, WALL, PATH, WALL, WALL},
        {PATH, PATH, PATH, PATH, PATH}
    };

    // Copying tempMaze to maze
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = tempMaze[i][j];
        }
    }
    
    printf("Maze layout:\n");
    printMaze();

    // Initialize visited cells
    initializeMaze();

    // Start finding path from (0,0) to (4,4)
    if (pathfind(0, 0, 4, 4)) {
        printf("A path exists from (0, 0) to (4, 4)!\n");
    } else {
        printf("No path exists from (0, 0) to (4, 4).\n");
    }

    return 0;
}