//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Number of rows
#define M 10 // Number of columns

// Directions for moving up, down, left, right
int row_direction[] = { -1, 1, 0, 0 };
int col_direction[] = { 0, 0, -1, 1 };

// The maze representation
int maze[N][M] = {
    { 1, 0, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 1, 0, 1, 0, 0, 0, 1, 1, 1, 0 },
    { 1, 0, 1, 0, 1, 1, 1, 0, 0, 0 },
    { 1, 1, 1, 0, 0, 0, 1, 1, 1, 0 },
    { 0, 0, 1, 1, 1, 1, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 0, 0, 0, 0, 1, 0 },
    { 0, 0, 1, 0, 1, 1, 1, 0, 1, 0 },
    { 1, 0, 1, 0, 0, 0, 0, 0, 1, 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
};

// Function to check if the position is valid for exploration
int is_safe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 1);
}

// Recursive function to solve the maze using depth-first search
int find_route(int x, int y, int path[N][M]) {
    // Check if we have reached the destination
    if (x == N - 1 && y == M - 1) {
        path[x][y] = 1; // Mark the destination on the path
        return 1;
    }

    // Check if the current position is safe for exploration
    if (is_safe(x, y)) {
        // Mark the cell as part of the solution path
        path[x][y] = 1;

        // Explore in all four directions
        for (int direction = 0; direction < 4; direction++) {
            int new_x = x + row_direction[direction];
            int new_y = y + col_direction[direction];

            // Recur to continue the path
            if (find_route(new_x, new_y, path)) {
                return 1; // Found a route to the destination
            }
        }

        // If no further routes found, backtrack
        path[x][y] = 0; // Unmark this cell from the path
    }

    return 0; // No valid route found
}

// A function to display the found path
void print_path(int path[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (path[i][j]) {
                printf(" * "); // Part of the path
            } else {
                printf(" . "); // Not part of the path
            }
        }
        printf("\n");
    }
}

// The main function to execute the maze route finder
int main() {
    int path[N][M] = { {0} }; // Initialize path array

    if (find_route(0, 0, path)) {
        printf("Path to exit found:\n");
        print_path(path); // Display the path found
    } else {
        printf("No path exists through the maze.\n");
    }

    return 0; // End of program
}