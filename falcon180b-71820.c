//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the maze
#define MAX_ROWS 10
#define MAX_COLS 20

// Define the structure for a cell in the maze
typedef struct {
    int x;
    int y;
    char wall;
} Cell;

// Function to generate a random maze
void generate_maze(Cell maze[MAX_ROWS][MAX_COLS]) {
    // Initialize all cells to have walls
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            maze[i][j].wall = 1;
        }
    }

    // Carve out a path from the top left corner to the bottom right corner
    int start_x = 0;
    int start_y = 0;
    int end_x = MAX_ROWS - 1;
    int end_y = MAX_COLS - 1;

    int path_x = start_x;
    int path_y = start_y;

    while (path_x!= end_x || path_y!= end_y) {
        int dir = rand() % 4;

        switch (dir) {
            case 0:
                if (path_y > 0 && maze[path_x][path_y - 1].wall == 0) {
                    path_y--;
                }
                break;
            case 1:
                if (path_x < MAX_ROWS - 1 && maze[path_x + 1][path_y].wall == 0) {
                    path_x++;
                }
                break;
            case 2:
                if (path_y < MAX_COLS - 1 && maze[path_x][path_y + 1].wall == 0) {
                    path_y++;
                }
                break;
            case 3:
                if (path_x > 0 && maze[path_x - 1][path_y].wall == 0) {
                    path_x--;
                }
                break;
        }

        maze[path_x][path_y].wall = 0;
    }
}

// Function to print the maze
void print_maze(Cell maze[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (maze[i][j].wall == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Create the maze
    Cell maze[MAX_ROWS][MAX_COLS];
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    return 0;
}