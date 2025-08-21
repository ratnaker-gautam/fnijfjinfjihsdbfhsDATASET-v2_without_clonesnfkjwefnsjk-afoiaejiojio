//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define MAZE_WALL '#'
#define MAZE_SPACE ' '
#define MAZE_START 'S'
#define MAZE_END 'E'

typedef struct {
    int x;
    int y;
} point;

int main() {
    char maze[MAZE_SIZE][MAZE_SIZE];
    int i, j;
    point start, end;

    for (i = 0; i < MAZE_SIZE; i++) {
        for (j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = MAZE_WALL;
        }
    }

    maze[0][0] = MAZE_START;
    maze[MAZE_SIZE - 1][MAZE_SIZE - 1] = MAZE_END;

    for (i = 1; i < MAZE_SIZE - 1; i++) {
        for (j = 1; j < MAZE_SIZE - 1; j++) {
            if (rand() % 2 == 0) {
                maze[i][j] = MAZE_SPACE;
            }
        }
    }

    for (i = 0; i < MAZE_SIZE; i++) {
        for (j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }

    start.x = 0;
    start.y = 0;
    end.x = MAZE_SIZE - 1;
    end.y = MAZE_SIZE - 1;

    if (solve_maze(maze, start, end)) {
        printf("The maze was solved!\n");
    } else {
        printf("The maze could not be solved.\n");
    }

    return 0;
}

int solve_maze(char maze[MAZE_SIZE][MAZE_SIZE], point start, point end) {
    int i, j;
    int queue[MAZE_SIZE * MAZE_SIZE][2];
    int head = 0;
    int tail = 0;

    queue[head][0] = start.x;
    queue[head][1] = start.y;
    head++;

    while (head != tail) {
        i = queue[tail][0];
        j = queue[tail][1];
        tail++;

        if (i == end.x && j == end.y) {
            return 1;
        }

        if (maze[i][j + 1] == MAZE_SPACE) {
            queue[head][0] = i;
            queue[head][1] = j + 1;
            head++;
        }

        if (maze[i][j - 1] == MAZE_SPACE) {
            queue[head][0] = i;
            queue[head][1] = j - 1;
            head++;
        }

        if (maze[i + 1][j] == MAZE_SPACE) {
            queue[head][0] = i + 1;
            queue[head][1] = j;
            head++;
        }

        if (maze[i - 1][j] == MAZE_SPACE) {
            queue[head][0] = i - 1;
            queue[head][1] = j;
            head++;
        }
    }

    return 0;
}