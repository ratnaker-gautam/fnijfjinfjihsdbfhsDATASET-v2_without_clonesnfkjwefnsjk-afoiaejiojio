//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

void print_maze(int maze[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[j][i] == 0)
                printf("  ");
            else
                printf("%c", (maze[j][i] == 1) ? '.' : '#');
        }
        printf("\n");
    }
}

void randomize_seed() {
    time_t t;
    struct tm tm;

    time(&t);
    localtime_r(&t, &tm);

    srand((unsigned int)tm.tm_sec + (unsigned int)tm.tm_min * 60 + (unsigned int)tm.tm_hour * 60 * 60);
}

Point direction_random() {
    Point dir;

    dir.x = rand() % 2 * 2 - 1;
    dir.y = rand() % 2 * 2 - 1;

    if (abs(dir.x) < abs(dir.y))
        dir.x = -dir.x;

    return dir;
}

void carve_wall(int maze[WIDTH][HEIGHT], int x, int y) {
    Point dir;

    maze[x][y] = 1;

    do {
        dir = direction_random();

        if (x + dir.x >= 0 && x + dir.x < WIDTH &&
            y + dir.y >= 0 && y + dir.y < HEIGHT &&
            maze[x + dir.x][y + dir.y] == 0) {

            maze[x + dir.x][y + dir.y] = 1;
            carve_wall(maze, x + dir.x, y + dir.y);
        }

    } while (dir.x != 0 || dir.y != 0);
}

int main() {
    int maze[WIDTH][HEIGHT];

    randomize_seed();
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++)
            maze[i][j] = 0;

    carve_wall(maze, rand() % WIDTH, rand() % HEIGHT);

    print_maze(maze);

    return 0;
}