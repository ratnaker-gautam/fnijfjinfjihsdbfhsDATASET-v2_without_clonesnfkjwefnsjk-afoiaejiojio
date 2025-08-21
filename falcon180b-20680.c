//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 50

typedef struct {
    int x;
    int y;
} Point;

void generate_maze(int maze[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = 1;
        }
    }

    srand(time(NULL));
    int start_x = rand() % MAX_SIZE;
    int start_y = rand() % MAX_SIZE;
    maze[start_x][start_y] = 0;

    Point frontier[MAX_SIZE * 2];
    int count = 1;
    frontier[0].x = start_x;
    frontier[0].y = start_y;

    while (count > 0) {
        int index = rand() % count;
        Point current = frontier[index];

        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};

        int k;
        for (k = 0; k < 4; k++) {
            int new_x = current.x + dx[k];
            int new_y = current.y + dy[k];

            if (new_x >= 0 && new_x < MAX_SIZE && new_y >= 0 && new_y < MAX_SIZE &&
                maze[new_x][new_y] == 1) {
                maze[new_x][new_y] = 0;
                frontier[count++] = (Point) {new_x, new_y};
                break;
            }
        }
    }
}

void print_maze(int maze[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[MAX_SIZE][MAX_SIZE];
    generate_maze(maze);
    print_maze(maze);

    return 0;
}