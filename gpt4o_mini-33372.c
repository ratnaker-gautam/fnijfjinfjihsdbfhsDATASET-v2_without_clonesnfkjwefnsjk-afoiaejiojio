//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef enum { WALL = '#', PATH = ' ' } Cell;

Cell maze[HEIGHT][WIDTH];

// Directions for moving north, east, south, and west
const int dx[] = {0, 1, 0, -1};
const int dy[] = {-1, 0, 1, 0};

// Function prototypes
void initialize_maze();
void carve_passages(int x, int y);
void display_maze();
int in_bounds(int x, int y);
int is_valid_move(int x, int y);

int main() {
    srand(time(NULL));  // Seed the random number generator
    initialize_maze();
    carve_passages(1, 1);  // Start carving from (1, 1)
    display_maze();
    
    return 0;
}

// Initialize the maze with walls and pathways
void initialize_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;  // Fill the maze with walls
        }
    }

    // Start and end positions
    maze[1][1] = PATH;
    maze[HEIGHT - 2][WIDTH - 2] = PATH;
}

// Randomly carve passages through the maze
void carve_passages(int x, int y) {
    int direction_order[4] = {0, 1, 2, 3};

    // Shuffle directions to randomize the maze generation
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = direction_order[i];
        direction_order[i] = direction_order[r];
        direction_order[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = direction_order[i];
        int nx = x + dx[dir] * 2;
        int ny = y + dy[dir] * 2;

        if (in_bounds(nx, ny) && is_valid_move(nx, ny)) {
            maze[y + dy[dir]][x + dx[dir]] = PATH;  // Carve the passage
            maze[ny][nx] = PATH;                     // Continue carving
            carve_passages(nx, ny);                  // Recursively carve
        }
    }
}

// Display the maze to the console
void display_maze() {
    printf("   A Medieval Maze\n");
    printf("###################\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
    printf("###################\n");
}

// Check if the coordinates are within maze bounds
int in_bounds(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

// Check if the move to the given coordinates is valid
int is_valid_move(int x, int y) {
    // A cell is valid for movement if there are no walls around it
    return maze[y][x] == WALL; // Ensure it's a wall before carving
}