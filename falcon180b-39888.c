//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

void init_maze(char maze[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void print_maze(const char maze[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%c", maze[i][j] + '0');
        }
        printf("\n");
    }
}

void solve_maze(char maze[N][M]) {
    int x = 0, y = 0;
    while (1) {
        printf("Current position: (%d, %d)\n", x, y);
        printf("Enter direction (w/a/s/d): ");
        char c = getchar();
        switch (c) {
            case 'w':
                if (y > 0 && maze[x][y - 1] == 0) {
                    y--;
                }
                break;
            case 'a':
                if (x > 0 && maze[x - 1][y] == 0) {
                    x--;
                }
                break;
            case's':
                if (y < M - 1 && maze[x][y + 1] == 0) {
                    y++;
                }
                break;
            case 'd':
                if (x < N - 1 && maze[x + 1][y] == 0) {
                    x++;
                }
                break;
            default:
                printf("Invalid direction\n");
        }
        if (maze[x][y] == 9) {
            printf("Congratulations! You reached the exit!\n");
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    char maze[N][M];
    init_maze(maze);
    print_maze(maze);
    solve_maze(maze);
    return 0;
}