//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

// Function to generate a random number between min and max
double rand_double(double min, double max) {
    return min + (max - min) * rand() / (RAND_MAX + 1.0);
}

// Function to generate a random maze
void generate_maze(int rows, int cols, double start_x, double start_y, double end_x, double end_y, double wall_width) {
    // Initialize maze with walls
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                printf("W");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    // Find start and end positions
    double x1 = start_x + rand_double(-wall_width, wall_width);
    double y1 = start_y + rand_double(-wall_width, wall_width);
    double x2 = end_x + rand_double(-wall_width, wall_width);
    double y2 = end_y + rand_double(-wall_width, wall_width);

    // Generate maze path
    printf("Start: (%f, %f)\n", x1, y1);
    printf("End: (%f, %f)\n\n", x2, y2);

    for (int i = 0; i < 1000; i++) {
        // Generate random direction
        double dx = rand_double(-1, 1);
        double dy = rand_double(-1, 1);

        // Move in random direction until a wall is encountered
        while ((x1 + dx >= 0 && x1 + dx <= rows && y1 + dy >= 0 && y1 + dy <= cols && (x1 + dx, y1 + dy)!= (x2, y2)) || (x2 + dx >= 0 && x2 + dx <= rows && y2 + dy >= 0 && y2 + dy <= cols && (x2 + dx, y2 + dy)!= (x1, y1))) {
            x1 += dx;
            y1 += dy;
        }

        // Change direction if a wall is encountered
        if (x1 + dx >= 0 && x1 + dx <= rows && y1 + dy >= 0 && y1 + dy <= cols && (x1 + dx, y1 + dy)!= (x2, y2)) {
            if ((x1 + dx, y1 + dy) == (x2, y2)) {
                printf("Path found!\n");
                break;
            } else if (x1 + dx == x2 && y1 + dy == y2) {
                printf("Path found!\n");
                break;
            } else if (x1 + dx == x2 && y1 + dy!= y2) {
                printf("Path found!\n");
                break;
            } else if (x1 + dx!= x2 && y1 + dy == y2) {
                printf("Path found!\n");
                break;
            } else {
                printf("Invalid path, try again.\n");
                continue;
            }
        } else {
            printf("Invalid path, try again.\n");
            continue;
        }
    }
}

int main() {
    // Parameters for maze generation
    int rows = 10;
    int cols = 10;
    double start_x = 0;
    double start_y = 0;
    double end_x = 0;
    double end_y = 0;
    double wall_width = 0.1;

    // Generate maze
    generate_maze(rows, cols, start_x, start_y, end_x, end_y, wall_width);

    return 0;
}