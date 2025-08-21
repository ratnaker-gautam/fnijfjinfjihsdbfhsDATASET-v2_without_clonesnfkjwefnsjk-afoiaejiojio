//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void generateMaze(int, int);
void printMaze();
int isPath(int, int);
void clearMaze();

int main() {
    srand(time(NULL));  // Seed the random number generator
    clearMaze();  // Clear the maze to start fresh
    
    // Begin initializing and generating the maze
    initializeMaze();
    generateMaze(1, 1);  // Start at position (1, 1)

    // Print the generated maze
    printMaze();
    
    // Allow the user to navigate the maze
    char move;
    int currentX = 1, currentY = 1;
    
    while (1) {
        printf("Current position: (%d, %d) [WASD to move, Q to quit]: ", currentY, currentX);
        scanf(" %c", &move);

        // Implement user movements
        if (move == 'Q') break;
        
        int newX = currentX, newY = currentY;

        // Check input and adjust position accordingly
        if (move == 'W') newY--;
        else if (move == 'A') newX--;
        else if (move == 'S') newY++;
        else if (move == 'D') newX++;

        // Validate new position
        if (isPath(newX, newY)) {
            currentX = newX;
            currentY = newY;
        } else {
            printf("Move blocked! Are there unseen dangers lurking?...\n");
        }
    }

    // Final message and exit
    printf("Exiting the maze. Be wary of what lies beyond...\n");
    return 0;
}

void clearMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';  // Default to walls
        }
    }
}

void initializeMaze() {
    // Initialize the edges with walls and spaces in the maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' ';  // Carve out passage
            } else {
                maze[i][j] = '#';  // Wall
            }
        }
    }
}

void generateMaze(int x, int y) {
    // Vector arrays for directions
    int directions[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}};
    int dir, newX, newY;

    // Shuffle the directions to randomize path generation
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = temp[0];
        directions[randIndex][1] = temp[1];
    }

    // Wander through the maze
    for (int i = 0; i < 4; i++) {
        dir = i;
        newX = x + directions[dir][0];
        newY = y + directions[dir][1];

        // Check bounds and if we can dig a path
        if (newX > 0 && newY > 0 && newX < WIDTH && newY < HEIGHT && maze[newY][newX] == '#') {
            maze[(y + newY) / 2][(x + newX) / 2] = ' ';  // Dig a path
            maze[newY][newX] = ' ';  // Carve out this new cell
            generateMaze(newX, newY);  // Recur to continue digging
        }
    }
}

void printMaze() {
    // Print the maze row by row
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isPath(int x, int y) {
    // Check if the proposed (x, y) position is a valid path
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] == ' ');
}