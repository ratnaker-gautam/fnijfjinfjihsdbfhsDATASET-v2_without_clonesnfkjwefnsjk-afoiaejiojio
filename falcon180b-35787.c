//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

void create_maze(char maze[ROW][COL]);
void print_maze(char maze[ROW][COL]);
void solve_maze(char maze[ROW][COL]);

int main() {
    srand(time(NULL));
    char maze[ROW][COL];
    create_maze(maze);
    print_maze(maze);
    solve_maze(maze);
    return 0;
}

void create_maze(char maze[ROW][COL]) {
    int x, y;
    for (x = 0; x < ROW; x++) {
        for (y = 0; y < COL; y++) {
            maze[x][y] = rand() % 2? 'X' : '.';
        }
    }
}

void print_maze(char maze[ROW][COL]) {
    int x, y;
    for (x = 0; x < ROW; x++) {
        for (y = 0; y < COL; y++) {
            printf("%c ", maze[x][y]);
        }
        printf("\n");
    }
}

void solve_maze(char maze[ROW][COL]) {
    int start_x = rand() % ROW;
    int start_y = rand() % COL;
    int end_x = rand() % ROW;
    int end_y = rand() % COL;

    while (maze[start_x][start_y]!= '.' ||
           maze[end_x][end_y]!= '.') {
        create_maze(maze);
    }

    int path_x = start_x;
    int path_y = start_y;
    while (path_x!= end_x || path_y!= end_y) {
        if (maze[path_x][path_y] == '.') {
            if (path_x > end_x) {
                path_x--;
            } else if (path_x < end_x) {
                path_x++;
            } else if (path_y > end_y) {
                path_y--;
            } else if (path_y < end_y) {
                path_y++;
            }
        } else {
            path_x = rand() % ROW;
            path_y = rand() % COL;
        }
    }

    printf("Path from (%d,%d) to (%d,%d):\n", start_x, start_y, end_x, end_y);
    while (path_x!= start_x || path_y!= start_y) {
        if (maze[path_x][path_y] == '.') {
            printf("(%d,%d) ", path_x, path_y);
            path_x--;
            path_y--;
        } else {
            path_x = rand() % ROW;
            path_y = rand() % COL;
        }
    }
    printf("\n");
}