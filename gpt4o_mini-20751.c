//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    bool visited;
} Cell;

Cell grid[HEIGHT][WIDTH];
Position start, end;

// Function to initialize the grid
void initializeGrid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 5 == 0) {
                grid[i][j].visited = true; // Random walls
                grid[i][j].position.x = j;
                grid[i][j].position.y = i;
            } else {
                grid[i][j].visited = false; // Free space
                grid[i][j].position.x = j;
                grid[i][j].position.y = i;
            }
        }
    }
    // Set start and end positions
    start.x = 0; start.y = 0; // Starting point
    end.x = WIDTH - 1; end.y = HEIGHT - 1; // Ending point
    grid[start.y][start.x].visited = false; // Start not a wall
    grid[end.y][end.x].visited = false; // End not a wall
}

// Function to display the grid
void displayGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].visited)
                printf("%c ", WALL);
            else if (i == start.y && j == start.x)
                printf("%c ", START);
            else if (i == end.y && j == end.x)
                printf("%c ", END);
            else
                printf("%c ", PATH);
        }
        printf("\n");
    }
}

// Function to check if position is within bounds and not visited
bool isValid(int x, int y) {
    return x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT && !grid[y][x].visited;
}

// Funny pathfinding function simulating a confused robot
bool findPath(Position pos) {
    if (pos.x == end.x && pos.y == end.y) {
        printf("Robot: Found the end! Time for a snack!\n");
        return true;
    }

    if (!isValid(pos.x, pos.y)) {
        printf("Robot: Oops! Just bumped into a wall. Not my fault!\n");
        return false;
    }

    printf("Robot: Moving to position (%d, %d).\n", pos.x, pos.y);
    grid[pos.y][pos.x].visited = true; // Mark the cell as visited

    // Simulate random movement in directions (because robots do that, right?)
    int direction = rand() % 4;
    Position nextPositions[4] = {
        {pos.x, pos.y - 1}, // Up
        {pos.x, pos.y + 1}, // Down
        {pos.x - 1, pos.y}, // Left
        {pos.x + 1, pos.y}  // Right
    };

    for (int i = 0; i < 4; i++) {
        Position newPos = nextPositions[(i + direction) % 4];
        if (findPath(newPos)) {
            return true;
        }
    }

    printf("Robot: Backtracking... why is nothing making sense?!\n");
    grid[pos.y][pos.x].visited = false; // Unmark as visited
    return false;
}

// Main function
int main() {
    printf("Welcome to the Robot Adventure! 🚀\n");
    initializeGrid();
    displayGrid();
    printf("Robot: Initiating pathfinding sequence...\n");

    if (findPath(start)) {
        printf("Robot: Path found! Awaiting further instructions.\n");
    } else {
        printf("Robot: No path found! Can I go home now?!\n");
    }

    return 0;
}