//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];

// Function prototypes
void initialize_maze();
void display_maze();
void generate_maze(int x, int y);
bool is_valid(int x, int y);
void add_passages(int x, int y);

int main() {
    srand(time(NULL)); // Seed for random generation
    initialize_maze();
    generate_maze(1, 1); // Start generating the maze from (1, 1)
    display_maze();
    return 0;
}

void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Create walls
            } else {
                maze[i][j] = PATH; // Start with all paths
            }
        }
    }
}

void display_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void generate_maze(int x, int y) {
    // Randomly order directions
    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} }; // Directions: down, right, up, left
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4; // Pick a random index
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[r][0];
        directions[i][1] = directions[r][1];
        directions[r][0] = temp[0];
        directions[r][1] = temp[1];
    }

    // Create passages
    for (int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];
        int newX = x + dx * 2;
        int newY = y + dy * 2;

        if (is_valid(newX, newY)) {
            maze[newY][newX] = PATH; // Mark the end of the passage
            maze[y + dy][x + dx] = PATH; // Mark the passage
            generate_maze(newX, newY); // Recursively generate the next part of the maze
        }
    }
}

bool is_valid(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return maze[y][x] == PATH; // Check if the position is a path
    }
    return false;
}