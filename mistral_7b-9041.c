//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
point start, end;
bool visited[HEIGHT][WIDTH];

bool is_valid(point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT &&
           !visited[p.y][p.x] && maze[p.y][p.x] != '#';
}

void print_maze(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
            if (j < WIDTH - 1)
                putchar(' ');
        }
        putchar('\n');
    }
}

void solve_maze(point current) {
    point next;
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    visited[current.y][current.x] = true;

    if (maze[current.y][current.x] == 'E') {
        printf("Solution found!\n");
        print_maze();
        exit(EXIT_SUCCESS);
    }

    for (int i = 0; i < 4; i++) {
        next.x = current.x + dx[i];
        next.y = current.y + dy[i];

        if (is_valid(next)) {
            maze[next.y][next.x] = ' ';
            solve_maze(next);
            maze[next.y][next.x] = maze[current.y][current.x];
        }
    }
}

int main() {
    int i, j;

    for (i = 0; i < HEIGHT; i++)
        for (j = 0; j < WIDTH; j++)
            maze[i][j] = '.' == (rand() % 2) ? '.' : '#';

    start.x = rand() % WIDTH;
    start.y = rand() % HEIGHT;
    maze[start.y][start.x] = 'S';

    end.x = rand() % WIDTH;
    end.y = rand() % HEIGHT;
    maze[end.y][end.x] = 'E';

    solve_maze(start);

    printf("No solution found.\n");
    print_maze();

    return EXIT_FAILURE;
}