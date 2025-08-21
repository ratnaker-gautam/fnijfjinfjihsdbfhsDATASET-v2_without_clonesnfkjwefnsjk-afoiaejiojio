//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL 'X'
#define PATH ' '
#define START 'S'
#define END 'E'

// Directions for moving in the maze: right, down, left, up
int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void generateMaze(int x, int y);
void displayMaze();
bool isValid(int x, int y);
void placeCharacters(Position start, Position end);

int main() {
    srand(time(0)); // Seed for random number generation
    initializeMaze();

    // Start generating maze from (1, 1)
    generateMaze(1, 1);

    // Set the start and end positions
    Position start = {1, 1};
    Position end = {HEIGHT - 2, WIDTH - 2};
    placeCharacters(start, end);

    // Display the generated maze
    displayMaze();

    return 0;
}

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Create walls
            } else {
                maze[i][j] = PATH; // Create paths
            }
        }
    }
    // Set the boundaries
    for (int i = 0; i < WIDTH; i++) {
        maze[0][i] = WALL;
        maze[HEIGHT - 1][i] = WALL;
    }
    for (int i = 0; i < HEIGHT; i++) {
        maze[i][0] = WALL;
        maze[i][WIDTH - 1] = WALL;
    }
}

void generateMaze(int x, int y) {
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isValid(newX, newY)) {
            maze[newX][newY] = PATH; // Create a path
            maze[x + directions[i][0] / 2][y + directions[i][1] / 2] = PATH; // Remove the wall between
            generateMaze(newX, newY);
        }
    }
}

bool isValid(int x, int y) {
    // check if the cell is within bounds and if it is a wall
    return (x > 0 && y > 0 && x < HEIGHT - 1 && y < WIDTH - 1 && maze[x][y] == WALL);
}

void placeCharacters(Position start, Position end) {
    maze[start.x][start.y] = START; // Place the starting point
    maze[end.x][end.y] = END; // Place the ending point
}

void displayMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}