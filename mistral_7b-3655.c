//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21
#define CELL_SIZE 2

typedef struct {
    int x, y;
} pos_t;

int maze[HEIGHT][WIDTH];

pos_t start = {10, 10};
pos_t end = {WIDTH - 11, HEIGHT - 11};

void print_maze() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (x == start.x && y == start.y)
                printf("S");
            else if (x == end.x && y == end.y)
                printf("E");
            else
                printf(maze[y][x] ? "  " : "#");
        }
        printf("\n");
    }
}

void generate_maze(int x, int y) {
    int dx[4] = {1, -1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};
    int i;

    maze[y][x] = 1;

    for (i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !maze[ny][nx]) {
            maze[y][x] = 0;
            generate_maze(nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = 0;

    generate_maze(start.x, start.y);
    print_maze();

    return 0;
}