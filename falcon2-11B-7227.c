//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x, y;
} Coord;

typedef struct {
    Coord start;
    Coord goal;
    int heuristic;
} AStarProblem;

bool a_star(AStarProblem* problem, Coord* solution) {
    int nrows = 10;
    int ncols = 10;
    int rows[nrows][ncols];
    int cols[nrows][ncols];
    Coord start = {0, 0};
    Coord goal = {9, 9};
    int heuristic = 10;
    int h[nrows][ncols];
    int f[nrows][ncols];
    int parent[nrows][ncols];
    int frontier[nrows][ncols];
    int closed[nrows][ncols];

    int x = start.x;
    int y = start.y;
    int g = 0;
    int fval = heuristic;
    frontier[x][y] = g + fval;
    closed[x][y] = 0;

    for (int i = 0; i < nrows; i++) {
        for (int j = 0; j < ncols; j++) {
            if (rows[i][j] == 0) {
                rows[i][j] = i;
                cols[i][j] = j;
            }
        }
    }

    while (true) {
        int min = 10000;
        int min_i = 0;
        int min_j = 0;

        for (int i = 0; i < nrows; i++) {
            for (int j = 0; j < ncols; j++) {
                if (closed[i][j] == 0 && frontier[i][j] < min) {
                    min = frontier[i][j];
                    min_i = i;
                    min_j = j;
                }
            }
        }

        if (min == 10000) {
            break;
        }

        closed[min_i][min_j] = 1;
        Coord curr = {min_i, min_j};
        int d = g + 1;

        if (curr.x == goal.x && curr.y == goal.y) {
            printf("Solution found:\n");
            printf("x: %d\ty: %d\n", curr.x, curr.y);
            *solution = curr;
            return true;
        }

        for (int i = 0; i < nrows; i++) {
            for (int j = 0; j < ncols; j++) {
                int dx = curr.x - i;
                int dy = curr.y - j;
                int nx = i + dx;
                int ny = j + dy;

                if (nx < 0 || nx >= nrows || ny < 0 || ny >= ncols || rows[nx][ny] == 0) {
                    continue;
                }

                if (rows[nx][ny] == 0 && closed[nx][ny] == 0) {
                    rows[nx][ny] = curr.x;
                    cols[nx][ny] = curr.y;
                }

                int new_g = g + 1;
                int new_f = new_g + heuristic;

                if (new_f < f[nx][ny]) {
                    f[nx][ny] = new_f;
                    parent[nx][ny] = curr.x;
                    frontier[nx][ny] = new_f;
                    h[nx][ny] = heuristic;
                    closed[nx][ny] = 1;
                }
            }
        }
    }

    return false;
}

int main() {
    int nrows = 10;
    int ncols = 10;
    int rows[nrows][ncols];
    int cols[nrows][ncols];
    Coord start = {0, 0};
    Coord goal = {9, 9};
    int heuristic = 10;
    int h[nrows][ncols];
    int f[nrows][ncols];
    int parent[nrows][ncols];
    int frontier[nrows][ncols];
    int closed[nrows][ncols];

    int x = start.x;
    int y = start.y;
    int g = 0;
    int fval = heuristic;
    frontier[x][y] = g + fval;
    closed[x][y] = 0;

    for (int i = 0; i < nrows; i++) {
        for (int j = 0; j < ncols; j++) {
            if (rows[i][j] == 0) {
                rows[i][j] = i;
                cols[i][j] = j;
            }
        }
    }

    while (true) {
        int min = 10000;
        int min_i = 0;
        int min_j = 0;

        for (int i = 0; i < nrows; i++) {
            for (int j = 0; j < ncols; j++) {
                if (closed[i][j] == 0 && frontier[i][j] < min) {
                    min = frontier[i][j];
                    min_i = i;
                    min_j = j;
                }
            }
        }

        if (min == 10000) {
            break;
        }

        closed[min_i][min_j] = 1;
        Coord curr = {min_i, min_j};
        int d = g + 1;

        if (curr.x == goal.x && curr.y == goal.y) {
            printf("Solution found:\n");
            printf("x: %d\ty: %d\n", curr.x, curr.y);
            return 0;
        }

        for (int i = 0; i < nrows; i++) {
            for (int j = 0; j < ncols; j++) {
                int dx = curr.x - i;
                int dy = curr.y - j;
                int nx = i + dx;
                int ny = j + dy;

                if (nx < 0 || nx >= nrows || ny < 0 || ny >= ncols || rows[nx][ny] == 0) {
                    continue;
                }

                if (rows[nx][ny] == 0 && closed[nx][ny] == 0) {
                    rows[nx][ny] = curr.x;
                    cols[nx][ny] = curr.y;
                }

                int new_g = g + 1;
                int new_f = new_g + heuristic;

                if (new_f < f[nx][ny]) {
                    f[nx][ny] = new_f;
                    parent[nx][ny] = curr.x;
                    frontier[nx][ny] = new_f;
                    h[nx][ny] = heuristic;
                    closed[nx][ny] = 1;
                }
            }
        }
    }

    return 0;
}