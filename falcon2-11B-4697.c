//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maze size
#define WIDTH 30
#define HEIGHT 30

// Define the maze structure
typedef struct {
    int grid[WIDTH][HEIGHT];
    int start[2];
    int end[2];
} maze_t;

// Function to initialize a maze
void init_maze(maze_t* maze) {
    maze->start[0] = rand() % WIDTH;
    maze->start[1] = rand() % HEIGHT;
    maze->end[0] = rand() % WIDTH;
    maze->end[1] = rand() % HEIGHT;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze->grid[i][j] = rand() % 2;
        }
    }
}

// Function to print a maze
void print_maze(maze_t* maze) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", maze->grid[i][j]);
        }
        printf("\n");
    }
    printf("Start at (%d, %d)\nEnd at (%d, %d)\n", maze->start[0], maze->start[1], maze->end[0], maze->end[1]);
}

// Function to solve a maze using depth-first search
void solve_maze(maze_t* maze) {
    // Initialize the solution grid
    int solution[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            solution[i][j] = -1;
        }
    }

    // Initialize the queue
    int q[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            q[i][j] = 0;
        }
    }

    // Enqueue the start and end points
    q[maze->start[0]][maze->start[1]] = 1;
    q[maze->end[0]][maze->end[1]] = 1;

    // Perform depth-first search
    int x, y;
    while (1) {
        x = q[0][0];
        y = q[0][1];
        printf("Visiting (%d, %d)\n", x, y);
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (q[i][j] == 1 && maze->grid[x][y] == maze->grid[i][j]) {
                    printf("Backtracking from (%d, %d)\n", i, j);
                    solution[x][y] = i;
                    x = i;
                    y = j;
                    break;
                }
            }
        }
        printf("Dequeued (%d, %d)\n", x, y);
        q[x][y] = 0;
        if (x == maze->end[0] && y == maze->end[1]) {
            break;
        }
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
                    if (maze->grid[x + i][y + j] == 1 && q[x + i][y + j] == 0) {
                        q[x + i][y + j] = 1;
                    }
                }
            }
        }
    }

    // Print the solution
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));
    maze_t maze;
    init_maze(&maze);
    print_maze(&maze);
    solve_maze(&maze);
    return 0;
}