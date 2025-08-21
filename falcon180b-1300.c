//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define HEIGHT 10
#define WIDTH 10
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];
int start_x, start_y, end_x, end_y;

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;
    maze[start_x][start_y] = START;
    maze[end_x][end_y] = END;
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void find_path(int x, int y) {
    int i, j;
    int path_x = x, path_y = y;
    while (path_x >= 0 && path_x < HEIGHT && path_y >= 0 && path_y < WIDTH) {
        if (maze[path_x][path_y] == PATH) {
            printf("Path found:\n");
            for (i = path_x; i >= 0; i--) {
                for (j = path_y; j >= 0; j--) {
                    if (maze[i][j] == PATH) {
                        printf("%d,%d ", i, j);
                        path_x = i;
                        path_y = j;
                        break;
                    }
                }
            }
        } else if (maze[path_x][path_y] == WALL) {
            printf("No path found.\n");
            return;
        } else {
            path_x--;
            path_y--;
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    find_path(start_x, start_y);
    return 0;
}