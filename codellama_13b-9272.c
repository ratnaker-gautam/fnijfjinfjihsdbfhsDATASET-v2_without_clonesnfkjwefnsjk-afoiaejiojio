//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
/*
 * Procedurally Generated Maze
 *
 * A program to generate a unique maze using a simple algorithm.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define WALL '#'
#define SPACE ' '

// Function to generate a random number between 0 and max
int random_num(int max) {
    return rand() % max;
}

// Function to generate a random direction (up, down, left, right)
int random_direction() {
    return rand() % 4;
}

// Function to generate a random starting point
void generate_starting_point(int maze[WIDTH][HEIGHT]) {
    int x, y;

    do {
        x = random_num(WIDTH);
        y = random_num(HEIGHT);
    } while (maze[x][y] != SPACE);

    maze[x][y] = SPACE;
}

// Function to generate a maze
void generate_maze(int maze[WIDTH][HEIGHT]) {
    int x, y, direction;

    generate_starting_point(maze);

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            if (maze[x][y] == SPACE) {
                direction = random_direction();

                switch (direction) {
                    case 0: // up
                        if (y > 0 && maze[x][y - 1] == SPACE) {
                            maze[x][y - 1] = WALL;
                            maze[x][y] = SPACE;
                        }
                        break;
                    case 1: // down
                        if (y < HEIGHT - 1 && maze[x][y + 1] == SPACE) {
                            maze[x][y + 1] = WALL;
                            maze[x][y] = SPACE;
                        }
                        break;
                    case 2: // left
                        if (x > 0 && maze[x - 1][y] == SPACE) {
                            maze[x - 1][y] = WALL;
                            maze[x][y] = SPACE;
                        }
                        break;
                    case 3: // right
                        if (x < WIDTH - 1 && maze[x + 1][y] == SPACE) {
                            maze[x + 1][y] = WALL;
                            maze[x][y] = SPACE;
                        }
                        break;
                }
            }
        }
    }
}

// Function to print the maze
void print_maze(int maze[WIDTH][HEIGHT]) {
    int x, y;

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int main() {
    int maze[WIDTH][HEIGHT];

    srand(time(NULL));

    generate_maze(maze);
    print_maze(maze);

    return 0;
}