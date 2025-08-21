//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL 'X'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;  // Fill the maze with walls
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void carvePath(Position pos) {
    maze[pos.y][pos.x] = PATH;  // Carve out the current position

    // Directions: right, down, left, up
    Position directions[4] = {
        {2, 0},   // right
        {0, 2},   // down
        {-2, 0},  // left
        {0, -2}   // up
    };

    // Shuffle directions to ensure randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Position temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Position newPos = { pos.x + directions[i].x, pos.y + directions[i].y };
        // Check bounds and if the position is a wall
        if (newPos.x > 0 && newPos.x < WIDTH - 1 && newPos.y > 0 && newPos.y < HEIGHT - 1 &&
            maze[newPos.y][newPos.x] == WALL) {
            // Carve between the current and new position
            maze[pos.y + directions[i].y / 2][pos.x + directions[i].x / 2] = PATH;
            carvePath(newPos);  // Recursive call to continue carving
        }
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    initializeMaze();

    // Start carving path from a random position
    Position start;
    start.x = (rand() % (WIDTH / 2)) * 2 + 1;  // Ensure it's odd
    start.y = (rand() % (HEIGHT / 2)) * 2 + 1; // Ensure it's odd

    carvePath(start);
    printMaze();  // Output the generated maze

    return 0;
}