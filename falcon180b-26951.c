//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//The maze is represented by a 2D array of characters where '.' represents an open cell, '#' represents a wall and 'S' represents the starting point.
char maze[10][10] = {
    {'.'},
    {'.'},
    {'.'},
    {'.'},
    {'.'},
    {'.'},
    {'.'},
    {'.'},
    {'.'},
    {'.'}
};

void print_maze(int x, int y) {
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze() {
    int x, y;

    //Set all cells to walls
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            maze[i][j] = '#';
        }
    }

    //Set the starting point
    maze[0][0] = 'S';

    //Set some cells to open
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            if(rand() % 2 == 0) {
                maze[i][j] = '.';
            }
        }
    }
}

void solve_maze(int x, int y) {
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};

    int path[100];
    int path_size = 0;

    path[path_size++] = x;
    path[path_size++] = y;

    while(path_size > 0) {
        int px = path[--path_size];
        int py = path[--path_size];

        for(int i=0; i<4; i++) {
            int nx = px + dx[i];
            int ny = py + dy[i];

            if(nx >= 0 && nx < 10 && ny >= 0 && ny < 10 && maze[nx][ny] == '.') {
                maze[nx][ny] = '*';
                maze[px][py] = '*';

                path[path_size++] = nx;
                path[path_size++] = ny;

                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    generate_maze();

    print_maze(0, 0);

    solve_maze(0, 0);

    print_maze(0, 0);

    return 0;
}