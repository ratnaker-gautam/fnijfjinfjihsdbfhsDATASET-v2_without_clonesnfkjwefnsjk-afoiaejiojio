//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];
point start = {1, 1}, end = {WIDTH - 2, HEIGHT - 2};

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf("%c", maze[i][j] | (visited[i][j] ? 0x20 : 0));
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT &&
           maze[y][x] != '#' && !visited[y][x];
}

void dfs(point current) {
    visited[current.y][current.x] = true;
    maze[current.y][current.x] = ' ';

    for (int dx = -1; dx <= 1; dx += 2)
        for (int dy = -1; dy <= 1; dy += 2)
            if (is_valid(current.x + dx, current.y + dy)) {
                point next = {current.x + dx, current.y + dy};
                dfs(next);
            }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = rand() % 2 ? '.' : '#';

    maze[start.y][start.x] = 'S';
    maze[end.y][end.x] = 'E';

    for (int i = 0; i < 100 && maze[end.y][end.x] != ' '; i++) {
        point current = {rand() % WIDTH, rand() % HEIGHT};
        if (!visited[current.y][current.x] && maze[current.y][current.x] == '.') {
            dfs(current);
            if (maze[end.y][end.x] == '.') {
                printf("Oh noes! The shocked monkey couldn't find a path!\n");
                print_maze();
                return 1;
            }
        }
    }

    printf("Yikes! The shocked monkey found a path!\n");
    print_maze();

    return 0;
}