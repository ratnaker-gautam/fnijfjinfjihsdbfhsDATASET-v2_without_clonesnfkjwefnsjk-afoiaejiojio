//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define constants for maze size and maximum depth
    const int MAZE_SIZE = 10;
    const int MAX_DEPTH = 10;

    // Create an array to store the maze
    int maze[MAZE_SIZE][MAZE_SIZE];
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = -1;
        }
    }

    // Function to generate a random maze
    void generate_maze(int maze[MAZE_SIZE][MAZE_SIZE], int max_depth) {
        // Seed the random number generator
        srand(time(NULL));

        // Mark the start and end positions as open
        maze[rand() % MAZE_SIZE][rand() % MAZE_SIZE] = 0;
        maze[rand() % MAZE_SIZE][rand() % MAZE_SIZE] = 0;

        // Recursive function to find a path from start to end
        int find_path(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int max_depth) {
            if (x == 0 && y == 0) {
                return 1;
            }
            if (x < 0 || x >= MAZE_SIZE || y < 0 || y >= MAZE_SIZE || maze[x][y] == 1 || max_depth == 0) {
                return 0;
            }

            // Mark the current cell as closed
            maze[x][y] = 1;

            // Recursively try to find a path in the adjacent cells
            int result1 = find_path(maze, x - 1, y, max_depth - 1);
            int result2 = find_path(maze, x + 1, y, max_depth - 1);
            int result3 = find_path(maze, x, y - 1, max_depth - 1);
            int result4 = find_path(maze, x, y + 1, max_depth - 1);

            int max_result = result1 > result2? result1 : result2;
            max_result = max_result > result3? max_result : result3;
            max_result = max_result > result4? max_result : result4;

            return max_result;
        }

        // Call the recursive function to find a path
        int path_found = find_path(maze, 0, 0, max_depth);

        if (path_found) {
            // Print the path from start to end
            int x = 0;
            int y = 0;
            while (x!= 0 && y!= 0) {
                if (maze[x][y] == 0) {
                    printf("(%d, %d) ", x, y);
                }
                x = maze[x][y];
                y = 0;
            }
            printf("\n");
        }
    }

    // Generate a random maze
    generate_maze(maze, MAX_DEPTH);

    return 0;
}