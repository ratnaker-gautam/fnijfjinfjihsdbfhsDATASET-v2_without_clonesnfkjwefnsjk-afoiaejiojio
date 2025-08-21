//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define WALL '#'
#define PATH '.'
#define START_X 0
#define START_Y 0
#define END_X COLS - 1
#define END_Y ROWS - 1

void print_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    int start_x, start_y, end_x, end_y;

    // Initialize maze with walls
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = WALL;
        }
    }

    // Set start and end points
    start_x = START_X;
    start_y = START_Y;
    end_x = END_X;
    end_y = END_Y;

    // Create path from start to end
    maze[start_x][start_y] = PATH;
    maze[end_x][end_y] = PATH;

    // Print maze
    print_maze(maze);

    // Move robot from start to end
    int x = start_x;
    int y = start_y;
    while (x!= end_x || y!= end_y) {
        if (maze[x][y] == PATH) {
            if (y < end_y && maze[x][y + 1] == PATH) {
                y++;
            } else if (y > end_y && maze[x][y - 1] == PATH) {
                y--;
            } else if (x < end_x && maze[x + 1][y] == PATH) {
                x++;
            } else if (x > end_x && maze[x - 1][y] == PATH) {
                x--;
            }
        }
    }

    // Print final position of robot
    printf("Robot reached the end at (%d,%d)\n", x, y);

    return 0;
}