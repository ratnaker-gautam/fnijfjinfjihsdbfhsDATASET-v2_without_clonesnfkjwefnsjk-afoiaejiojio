//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10

typedef struct {
    int x;
    int y;
} point;

bool visited[N][N];
char maze[N][N];

void print_maze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

bool is_safe(point p) {
    return p.x >= 0 && p.x < N && p.y >= 0 && p.y < N && !visited[p.x][p.y];
}

bool generate_maze(point p) {
    if (!is_safe(p)) {
        return false;
    }

    visited[p.x][p.y] = true;

    int directions[] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int d = directions[r];
        directions[r] = directions[i];
        directions[i] = d;
    }

    for (int i = 0; i < 4; i++) {
        int d = directions[i];
        point np;
        switch (d) {
            case 0:
                np.x = p.x - 1;
                np.y = p.y;
                break;
            case 1:
                np.x = p.x + 1;
                np.y = p.y;
                break;
            case 2:
                np.x = p.x;
                np.y = p.y - 1;
                break;
            case 3:
                np.x = p.x;
                np.y = p.y + 1;
                break;
        }

        if (generate_maze(np)) {
            maze[p.x][p.y] = ' ';
            switch (d) {
                case 0:
                    maze[p.x - 1][p.y] = ' ';
                    break;
                case 1:
                    maze[p.x + 1][p.y] = ' ';
                    break;
                case 2:
                    maze[p.x][p.y - 1] = ' ';
                    break;
                case 3:
                    maze[p.x][p.y + 1] = ' ';
                    break;
            }
            return true;
        }
    }

    visited[p.x][p.y] = false;
    return false;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = '#';
            visited[i][j] = false;
        }
    }

    point p;
    p.x = 0;
    p.y = 0;

    generate_maze(p);

    print_maze();

    return 0;
}