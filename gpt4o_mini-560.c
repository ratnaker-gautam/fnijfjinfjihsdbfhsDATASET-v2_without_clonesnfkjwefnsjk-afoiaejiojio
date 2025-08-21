//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

// Directions for moving in the maze: right, down, left, up
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

// Structure to hold coordinates
typedef struct {
    int x, y;
} Point;

// Function prototypes
void printMaze(char maze[N][N]);
int isSafe(char maze[N][N], int x, int y);
int solveMaze(char maze[N][N], Point start, Point end, char solution[N][N]);

int main() {
    char maze[N][N] = {
        {WALL, WALL, WALL, WALL, WALL},
        {START, PATH, PATH, WALL, END},
        {WALL, PATH, WALL, WALL, WALL},
        {WALL, PATH, PATH, PATH, WALL},
        {WALL, WALL, WALL, WALL, WALL}
    };

    Point start = {1, 0}; // Starting point (S)
    Point end = {1, 4};   // Ending point (E)

    printf("Original Maze:\n");
    printMaze(maze);
    
    char solution[N][N];
    // Initialize solution matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            solution[i][j] = WALL;
        }
    }
    
    if (solveMaze(maze, start, end, solution)) {
        printf("\nMaze solution found:\n");
        printMaze(solution);
    } else {
        printf("\nNo solution exists.\n");
    }

    return 0;
}

void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int isSafe(char maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == PATH || maze[x][y] == END));
}

int solveMaze(char maze[N][N], Point start, Point end, char solution[N][N]) {
    int x = start.x, y = start.y;

    // Mark the current cell in the solution path
    solution[x][y] = START;

    // If reached the end, return true
    if (x == end.x && y == end.y) {
        return 1;
    }

    // Explore all four directions
    for (int dir = 0; dir < 4; dir++) {
        int newX = x + rowDir[dir];
        int newY = y + colDir[dir];

        if (isSafe(maze, newX, newY)) {
            // Move to the new cell
            // Mark this cell in the solution path
            solution[newX][newY] = PATH;

            // Recursive call to check if the move leads to a solution
            if (solveMaze(maze, (Point){newX, newY}, end, solution)) {
                return 1;
            }

            // Backtrack, unmark this cell
            solution[newX][newY] = WALL;
        }
    }
    
    return 0; // Dead end, backtrack
}