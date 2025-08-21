//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

void generate_maze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void solve_maze(char maze[HEIGHT][WIDTH]) {
    int start_x = 0;
    int start_y = 0;
    int end_x = HEIGHT - 1;
    int end_y = WIDTH - 1;

    while (start_x!= end_x || start_y!= end_y) {
        Point path[1000];
        int path_size = 0;

        if (maze[start_x][start_y] == '.') {
            path[path_size++] = (Point) { start_x, start_y };
            maze[start_x][start_y] = '*';
        }

        while (path_size > 0) {
            int index = rand() % path_size;
            Point current = path[index];

            int dx[] = {-1, 0, 1, 0};
            int dy[] = {0, 1, 0, -1};

            for (int k = 0; k < 4; ++k) {
                int nx = current.x + dx[k];
                int ny = current.y + dy[k];

                if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH &&
                    maze[nx][ny] == '.') {
                    path[path_size++] = (Point) { nx, ny };
                    maze[nx][ny] = '*';
                    break;
                }
            }

            path[index] = path[--path_size];
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);

    solve_maze(maze);

    return 0;
}