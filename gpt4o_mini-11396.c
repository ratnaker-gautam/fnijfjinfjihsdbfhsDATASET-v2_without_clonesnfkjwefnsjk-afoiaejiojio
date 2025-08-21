//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

typedef struct {
    int x, y;
} Position;

typedef struct {
    int visited;
    int right, down, left, up;
} Cell;

Cell maze[WIDTH][HEIGHT];

void initializeMaze() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            maze[x][y].visited = 0;
            maze[x][y].right = maze[x][y].down = maze[x][y].left = maze[x][y].up = 1; // All walls are present
        }
    }
}

void removeWall(Position current, int direction) {
    switch (direction) {
        case UP:
            maze[current.x][current.y].up = 0;
            maze[current.x][current.y - 1].down = 0;
            break;
        case DOWN:
            maze[current.x][current.y].down = 0;
            maze[current.x][current.y + 1].up = 0;
            break;
        case LEFT:
            maze[current.x][current.y].left = 0;
            maze[current.x - 1][current.y].right = 0;
            break;
        case RIGHT:
            maze[current.x][current.y].right = 0;
            maze[current.x + 1][current.y].left = 0;
            break;
    }
}

int hasUnvisitedNeighbors(Position current) {
    if (current.y > 0 && !maze[current.x][current.y - 1].visited) return 1; // Up
    if (current.y < HEIGHT - 1 && !maze[current.x][current.y + 1].visited) return 1; // Down
    if (current.x > 0 && !maze[current.x - 1][current.y].visited) return 1; // Left
    if (current.x < WIDTH - 1 && !maze[current.x + 1][current.y].visited) return 1; // Right
    return 0;
}

void generateMaze(Position current) {
    maze[current.x][current.y].visited = 1;

    while (hasUnvisitedNeighbors(current)) {
        int direction;
        int directions[4] = {UP, DOWN, LEFT, RIGHT};
        int r = rand() % 4;

        for (int i = 0; i < 4; i++) {
            direction = directions[(r + i) % 4];
            Position neighbor = current;

            switch (direction) {
                case UP: neighbor.y--; break;
                case DOWN: neighbor.y++; break;
                case LEFT: neighbor.x--; break;
                case RIGHT: neighbor.x++; break;
            }

            if (neighbor.x >= 0 && neighbor.x < WIDTH &&
                neighbor.y >= 0 && neighbor.y < HEIGHT &&
                !maze[neighbor.x][neighbor.y].visited) {
                removeWall(current, direction);
                generateMaze(neighbor);
                break;
            }
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[x][y].visited) {
                printf("  "); // Path
            } else {
                printf("██"); // Wall
            }
            if (maze[x][y].right) printf("█"); // Right wall
        }
        printf("\n");
        for (int x = 0; x < WIDTH; x++) {
            if (maze[x][y].down) {
                printf("█"); // Bottom walls
            } else {
                printf("  "); // No bottom wall
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeMaze();
    
    Position start = {0, 0}; // Start position
    generateMaze(start);
    
    printMaze();

    return 0;
}