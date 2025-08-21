//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 10

char maze[SIZE][SIZE];
int start_x, start_y, end_x, end_y;

void generate_maze(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2? 'X' : '.';
        }
    }
    start_x = rand() % SIZE;
    start_y = rand() % SIZE;
    end_x = rand() % SIZE;
    end_y = rand() % SIZE;
    while (maze[start_x][start_y] == 'X' || maze[end_x][end_y] == 'X') {
        start_x = rand() % SIZE;
        start_y = rand() % SIZE;
        end_x = rand() % SIZE;
        end_y = rand() % SIZE;
    }
    maze[start_x][start_y] = 'S';
    maze[end_x][end_y] = 'E';
}

void print_maze(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int valid_move(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y]!= 'X') {
        return 1;
    }
    return 0;
}

void find_route(int x, int y) {
    if (x == end_x && y == end_y) {
        printf("Found route:\n");
        while (x!= start_x || y!= start_y) {
            printf("(%d,%d) ", x, y);
            if (maze[x][y] == 'E') {
                printf("-> (%d,%d)\n", end_x, end_y);
                break;
            }
            x -= maze[x][y] == 'L'? 1 : 0;
            y -= maze[x][y] == 'U'? 1 : 0;
        }
        return;
    }
    int dx[] = {0, 0, -1, 1}, dy[] = {-1, 1, 0, 0};
    int i;
    for (i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (valid_move(nx, ny)) {
            maze[x][y] = '.';
            maze[nx][ny] = '.';
            find_route(nx, ny);
            maze[nx][ny] = 'X';
            maze[x][y] = 'X';
        }
    }
}

int main(void) {
    srand(time(NULL));
    generate_maze();
    print_maze();
    find_route(start_x, start_y);
    return 0;
}