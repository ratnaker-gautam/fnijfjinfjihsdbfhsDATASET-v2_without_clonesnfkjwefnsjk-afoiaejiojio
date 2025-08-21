//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
/*
 * Cryptic Maze Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} coordinate_t;

void print_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[ROWS][COLS]) {
    // Initialize the maze with walls
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = WALL;
        }
    }

    // Generate the starting point
    int start_x = rand() % ROWS;
    int start_y = rand() % COLS;
    maze[start_x][start_y] = PATH;

    // Generate the ending point
    int end_x = rand() % ROWS;
    int end_y = rand() % COLS;
    maze[end_x][end_y] = PATH;

    // Generate the maze
    coordinate_t current = {start_x, start_y};
    while (current.x != end_x || current.y != end_y) {
        int direction = rand() % 4;
        switch (direction) {
            case 0: // North
                if (current.y - 1 >= 0 && maze[current.x][current.y - 1] == WALL) {
                    current.y--;
                    maze[current.x][current.y] = PATH;
                }
                break;
            case 1: // South
                if (current.y + 1 < COLS && maze[current.x][current.y + 1] == WALL) {
                    current.y++;
                    maze[current.x][current.y] = PATH;
                }
                break;
            case 2: // East
                if (current.x + 1 < ROWS && maze[current.x + 1][current.y] == WALL) {
                    current.x++;
                    maze[current.x][current.y] = PATH;
                }
                break;
            case 3: // West
                if (current.x - 1 >= 0 && maze[current.x - 1][current.y] == WALL) {
                    current.x--;
                    maze[current.x][current.y] = PATH;
                }
                break;
        }
    }
}

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}