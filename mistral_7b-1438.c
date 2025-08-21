//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 35
#define HEIGHT 20

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void print_maze(void);
void generate_maze(point start);
void dfs(point p);
void set_wall(point p);
void set_path(point p);

int main(void) {
    srand(time(NULL));
    point start = {1, 1};

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = '#';
            visited[i][j] = 0;
        }
    }

    generate_maze(start);
    print_maze();

    return 0;
}

void print_maze(void) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("%s", i == 0 ? "|----" : "|");
            }
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(point start) {
    visited[start.y][start.x] = 1;
    dfs(start);
}

void dfs(point p) {
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nx = p.x + dx[i];
        int ny = p.y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && visited[ny][nx] == 0) {
            set_wall(p);
            visited[ny][nx] = 1;
            dfs((point){nx, ny});
        }
    }
}

void set_wall(point p) {
    maze[p.y][p.x] = ' ';
}

void set_path(point p) {
    maze[p.y][p.x] = ' ';
    visited[p.y][p.x] = 1;
}