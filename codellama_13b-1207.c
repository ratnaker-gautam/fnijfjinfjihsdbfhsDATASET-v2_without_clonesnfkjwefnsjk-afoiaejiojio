//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
// Procedurally generated maze example program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

typedef struct {
    int x, y;
} Cell;

void draw_maze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void generate_maze(int maze[N][N]) {
    srand(time(NULL));

    Cell start;
    start.x = rand() % N;
    start.y = rand() % N;

    Cell current;
    current.x = start.x;
    current.y = start.y;

    while (1) {
        int x = rand() % 4;
        int y = rand() % 4;

        if (x == 0 && current.x > 0 && maze[current.x - 1][current.y] == 0) {
            maze[current.x][current.y] = 1;
            maze[current.x - 1][current.y] = 1;
            current.x--;
        } else if (x == 1 && current.x < N - 1 && maze[current.x + 1][current.y] == 0) {
            maze[current.x][current.y] = 1;
            maze[current.x + 1][current.y] = 1;
            current.x++;
        } else if (y == 0 && current.y > 0 && maze[current.x][current.y - 1] == 0) {
            maze[current.x][current.y] = 1;
            maze[current.x][current.y - 1] = 1;
            current.y--;
        } else if (y == 1 && current.y < N - 1 && maze[current.x][current.y + 1] == 0) {
            maze[current.x][current.y] = 1;
            maze[current.x][current.y + 1] = 1;
            current.y++;
        } else {
            break;
        }
    }
}

int main() {
    int maze[N][N];

    generate_maze(maze);

    draw_maze(maze);

    return 0;
}