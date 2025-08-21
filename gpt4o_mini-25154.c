//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

void generate_maze(char maze[HEIGHT][WIDTH]) {
    // Initialize maze with walls
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            maze[y][x] = WALL;
        }
    }

    // Random starting position, must be even for correct maze
    int start_x = (rand() % (WIDTH / 2)) * 2 + 1;
    int start_y = (rand() % (HEIGHT / 2)) * 2 + 1;
    maze[start_y][start_x] = PATH;

    // DFS variables
    int stack[WIDTH * HEIGHT][2];
    int top = 0;

    // Push starting position to the stack
    stack[top][0] = start_y;
    stack[top][1] = start_x;
    top++;

    // Directions: up, down, left, right
    int dir[4][2] = { { -2, 0 }, { 2, 0 }, { 0, -2 }, { 0, 2 } };

    while (top > 0) {
        // Pop position from stack
        top--;
        int y = stack[top][0];
        int x = stack[top][1];

        // Random shuffle directions
        for (int i = 0; i < 4; ++i) {
            int j = rand() % 4;
            int temp[] = { dir[i][0], dir[i][1] };
            dir[i][0] = dir[j][0];
            dir[i][1] = dir[j][1];
            dir[j][0] = temp[0];
            dir[j][1] = temp[1];
        }

        // Check all directions
        for (int i = 0; i < 4; ++i) {
            int new_y = y + dir[i][0];
            int new_x = x + dir[i][1];
            int between_y = y + dir[i][0] / 2;
            int between_x = x + dir[i][1] / 2;

            // Check bounds and if it's a wall
            if (new_y > 0 && new_y < HEIGHT-1 && new_x > 0 && new_x < WIDTH-1 && maze[new_y][new_x] == WALL) {
                // Create passage
                maze[new_y][new_x] = PATH;
                maze[between_y][between_x] = PATH;

                // Push new position to stack
                stack[top][0] = new_y;
                stack[top][1] = new_x;
                top++;
            }
        }
    }
}

void print_maze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);

    return 0;
}