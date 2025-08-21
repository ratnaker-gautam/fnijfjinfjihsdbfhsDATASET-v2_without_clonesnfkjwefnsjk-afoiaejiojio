//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROWS 4
#define COLS 5
#define START {3, 0}
#define END {0, 4}

typedef struct {
    int x;
    int y;
} coord;

bool is_valid(int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS;
}

int main() {
    int maze[ROWS][COLS] = {
        {1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 1, 1, 0},
        {1, 1, 0, 1, 1}
    };

    coord start = START;
    coord end = END;

    int min_distance[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            min_distance[i][j] = INT_MAX;
        }
    }

    min_distance[start.x][start.y] = 0;

    while (true) {
        coord best_coord = {-1, -1};
        int best_distance = INT_MAX;

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (min_distance[i][j] == INT_MAX) {
                    continue;
                }

                coord current = {i, j};
                if (current.x == end.x && current.y == end.y) {
                    goto done;
                }

                coord neighbors[4] = {
                    {i, j - 1},
                    {i, j + 1},
                    {i - 1, j},
                    {i + 1, j}
                };

                for (int k = 0; k < 4; k++) {
                    coord neighbor = neighbors[k];
                    if (!is_valid(neighbor.x, neighbor.y)) {
                        continue;
                    }

                    int distance = min_distance[i][j] + 1;
                    if (distance < min_distance[neighbor.x][neighbor.y]) {
                        min_distance[neighbor.x][neighbor.y] = distance;
                    }

                    if (distance < best_distance) {
                        best_distance = distance;
                        best_coord = neighbor;
                    }
                }
            }
        }

        if (best_coord.x == -1) {
            goto no_path;
        }

        min_distance[best_coord.x][best_coord.y] = best_distance;
    }

no_path:
    printf("No path found.\n");
    return 1;

done:
    printf("Path found with distance %d:\n", min_distance[end.x][end.y]);
    int path[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            path[i][j] = 0;
        }
    }

    coord current = end;
    while (!(current.x == start.x && current.y == start.y)) {
        coord neighbors[4] = {
            {current.x, current.y - 1},
            {current.x, current.y + 1},
            {current.x - 1, current.y},
            {current.x + 1, current.y}
        };

        for (int k = 0; k < 4; k++) {
            coord neighbor = neighbors[k];
            if (!is_valid(neighbor.x, neighbor.y)) {
                continue;
            }

            if (min_distance[neighbor.x][neighbor.y] == min_distance[current.x][current.y] - 1) {
                current = neighbor;
                path[current.x][current.y] = 1;
                break;
            }
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }

    return 0;
}