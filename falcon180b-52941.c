//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the maze
void print_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

// Function to generate the maze
void generate_maze(char maze[HEIGHT][WIDTH]) {
    int start_x = rand_int(0, WIDTH - 1);
    int start_y = rand_int(0, HEIGHT - 1);

    maze[start_y][start_x] = 1;

    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int current_direction = rand() % 4;

    while (1) {
        int new_x = start_x + directions[current_direction][0];
        int new_y = start_y + directions[current_direction][1];

        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && maze[new_y][new_x] == 0) {
            maze[new_y][new_x] = 1;
            start_x = new_x;
            start_y = new_y;
        } else {
            current_direction = (current_direction + 1) % 4;
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);

    print_maze(maze);

    return 0;
}