//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int maze[N][M];

void init_maze() {
    int x, y;
    for (x = 0; x < N; x++) {
        for (y = 0; y < M; y++) {
            maze[x][y] = rand() % 2;
        }
    }
}

void print_maze() {
    int x, y;
    for (x = 0; x < N; x++) {
        for (y = 0; y < M; y++) {
            if (maze[x][y] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void dfs(int x, int y) {
    int i, j, count = 0;
    maze[x][y] = 2;
    count++;

    if (x > 0 && maze[x - 1][y] == 1) {
        dfs(x - 1, y);
        count++;
    }

    if (y > 0 && maze[x][y - 1] == 1) {
        dfs(x, y - 1);
        count++;
    }

    if (x < N - 1 && maze[x + 1][y] == 1) {
        dfs(x + 1, y);
        count++;
    }

    if (y < M - 1 && maze[x][y + 1] == 1) {
        dfs(x, y + 1);
        count++;
    }

    if (count == 1) {
        printf("Dead End\n");
    } else {
        printf("Success\n");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    print_maze();

    int start_x, start_y, end_x, end_y;
    printf("Enter start position (x y): ");
    scanf("%d %d", &start_x, &start_y);
    printf("Enter end position (x y): ");
    scanf("%d %d", &end_x, &end_y);

    if (maze[start_x][start_y] == 1 || maze[end_x][end_y] == 1) {
        printf("Invalid position\n");
        return 0;
    }

    dfs(start_x, start_y);

    return 0;
}