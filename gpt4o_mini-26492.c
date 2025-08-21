//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Point;

char maze[HEIGHT][WIDTH];
Point directions[4] = {
    {0, 2},  // Down
    {2, 0},  // Right
    {0, -2}, // Up
    {-2, 0}  // Left
};

void initialize_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

bool is_valid_point(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == WALL);
}

void generate_maze(int x, int y) {
    maze[y][x] = PATH;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x;
        int ny = y + directions[i].y;
        int nx1 = x + directions[i].x / 2;
        int ny1 = y + directions[i].y / 2;

        if (is_valid_point(nx, ny)) {
            maze[ny1][nx1] = PATH; // Create a path between current and next cell
            generate_maze(nx, ny);
        }
    }
}

void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_maze();

    // Start the maze generation from a random position (odd values)
    int startX = rand() % (WIDTH / 2) * 2 + 1;
    int startY = rand() % (HEIGHT / 2) * 2 + 1;
    
    generate_maze(startX, startY);
    print_maze();

    return 0;
}