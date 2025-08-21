//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Direction;

Coordinate start;
Coordinate end;
Direction dir;
int maze[10][10];
int visited[10][10];

void generate_maze() {
    int i, j;
    int x_start = rand() % 10;
    int y_start = rand() % 10;
    int x_end = rand() % 10;
    int y_end = rand() % 10;

    start.x = x_start;
    start.y = y_start;
    end.x = x_end;
    end.y = y_end;

    dir.x = (x_end - x_start) / 10;
    dir.y = (y_end - y_start) / 10;
    dir.dx = -dir.x;
    dir.dy = -dir.y;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (i == start.x && j == start.y)
                maze[i][j] = 'S';
            else if (i == end.x && j == end.y)
                maze[i][j] = 'E';
            else if (visited[i][j] == 0) {
                int n = 0;
                int k = 0;
                Coordinate pos;

                pos.x = i;
                pos.y = j;
                while (n < 10) {
                    Coordinate next;

                    next.x = pos.x + dir.dx;
                    next.y = pos.y + dir.dy;
                    if (next.x >= 0 && next.x < 10 && next.y >= 0 && next.y < 10) {
                        if (maze[next.x][next.y] == '.') {
                            maze[next.x][next.y] = '#';
                            visited[next.x][next.y] = 1;
                            pos = next;
                            n++;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    generate_maze();
    printf("    S E\n");
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == 0 || i == 9 || j == 0 || j == 9)
                printf("%c", maze[i][j]);
            else
                printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    printf("    S E\n");
    return 0;
}