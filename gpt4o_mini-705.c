//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int x;
    int y;
} Position;

enum {
    WALL = 0, 
    PATH = 1
};

int maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void generateMaze(int x, int y);
void displayMaze();
int isValidMove(int x, int y);
void printSolution(Position path[], int pathLength);
int solveMaze(Position start, Position end, Position path[], int *pathLength);

int main() {
    srand(time(NULL));
    
    // Initialize and generate the maze
    initializeMaze();
    generateMaze(1, 1);
    displayMaze();

    // Solve the maze
    Position start = {1, 1};
    Position end = {HEIGHT - 2, WIDTH - 2};
    Position path[WIDTH * HEIGHT];
    int pathLength = 0;

    if (solveMaze(start, end, path, &pathLength)) {
        printSolution(path, pathLength);
    } else {
        printf("No solution found!\n");
    }

    return 0;
}

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL; // Start with everything as walls
        }
    }
}

void generateMaze(int x, int y) {
    int directions[4][2] = {
        {0, 2}, {2, 0}, {0, -2}, {-2, 0}
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    // Generate paths
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (isValidMove(nx, ny)) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH; // Remove wall
            maze[ny][nx] = PATH; // Create path
            generateMaze(nx, ny); // Recurse
        }
    }
}

void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x] == WALL ? '#' : ' ');
        }
        printf("\n");
    }
}

int isValidMove(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == WALL);
}

void printSolution(Position path[], int pathLength) {
    for (int i = 0; i < pathLength; i++) {
        printf("Step %d: (%d, %d)\n", i + 1, path[i].y, path[i].x);
    }
}

int solveMaze(Position start, Position end, Position path[], int *pathLength) {
    int x = start.x;
    int y = start.y;
    
    if (x == end.x && y == end.y) {
        path[(*pathLength)++] = start;
        return 1; // Found the end
    }

    int directions[4][2] = {
        {0, 1}, {1, 0}, {0, -1}, {-1, 0}
    };

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (isValidMove(nx, ny)) {
            maze[ny][nx] = WALL; // Mark as visited
            path[(*pathLength)++] = (Position) {nx, ny};

            if (solveMaze((Position) {nx, ny}, end, path, pathLength)) {
                return 1; // If solution found
            }

            (*pathLength)--; // Backtrack
        }
    }
    
    return 0; // No solution found
}