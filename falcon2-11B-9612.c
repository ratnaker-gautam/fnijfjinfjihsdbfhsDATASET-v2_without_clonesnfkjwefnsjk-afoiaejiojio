//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Function to generate a random number between min and max (inclusive)
int rand_num(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Function to generate a random permutation of array indices
int* random_permutation(int arr[], int n) {
    int i, j, tmp;
    int* permutation = (int*) malloc(n * sizeof(int));

    // Initialize permutation array to zero
    for (i = 0; i < n; i++)
        permutation[i] = 0;

    // Generate permutation
    for (i = 0; i < n; i++) {
        j = rand_num(i, n - 1);
        tmp = permutation[i];
        permutation[i] = permutation[j];
        permutation[j] = tmp;
    }

    return permutation;
}

// Function to create a maze
void create_maze(int maze[WIDTH][HEIGHT]) {
    int i, j, k, n;

    // Initialize maze to zero
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++)
            maze[i][j] = 0;
    }

    // Start from a random point and generate a path to the end
    int start_x = rand_num(0, WIDTH - 1);
    int start_y = rand_num(0, HEIGHT - 1);
    int end_x = rand_num(0, WIDTH - 1);
    int end_y = rand_num(0, HEIGHT - 1);

    while (start_x!= end_x && start_y!= end_y) {
        int x = rand_num(start_x - 1, start_x + 1);
        int y = rand_num(start_y - 1, start_y + 1);
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == 0) {
            maze[x][y] = 1;
            start_x = x;
            start_y = y;
        }
    }

    // Add walls to the rest of the maze
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 0) {
                n = rand_num(0, WIDTH - 1);
                while (n == i || maze[n][j] == 1)
                    n = rand_num(0, WIDTH - 1);
                maze[i][j] = 1;
                maze[n][j] = 1;
            }
        }
    }
}

// Function to print the maze
void print_maze(int maze[WIDTH][HEIGHT]) {
    int i, j;
    printf("  0 1 2 3 4 5 6 7 8 9\n");
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 1)
                printf(" %d ", j + 1);
            else
                printf("  ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int maze[WIDTH][HEIGHT];

    create_maze(maze);
    print_maze(maze);

    return 0;
}