//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} coord;

void generate_maze(int m, int n, int start_x, int start_y) {
    coord start = {start_x, start_y};
    coord end = {0, 0};

    int i, j;
    int visited[m][n];
    int size = m * n;

    srand(time(NULL));
    int r = rand() % size;
    int c = rand() % size;
    end.x = c;
    end.y = r;

    visited[start.x][start.y] = 1;

    printf("Generating Maze...\n");

    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", visited[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            if (visited[i][j] == 0) {
                int x, y;
                x = i;
                y = j;

                while (1) {
                    int dir[4] = {1, 0, -1, 0};
                    int ndir = rand() % 4;
                    x = x + dir[ndir];
                    y = y + dir[ndir];

                    if (x < 0 || x >= m || y < 0 || y >= n || visited[x][y]) {
                        continue;
                    }

                    visited[x][y] = 1;

                    if (x == end.x && y == end.y) {
                        break;
                    }
                }
            }
        }
    }

    printf("Maze Generated!\n");

    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            if (visited[i][j] == 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int m = 10;
    int n = 10;
    int start_x = 5;
    int start_y = 5;

    generate_maze(m, n, start_x, start_y);

    return 0;
}