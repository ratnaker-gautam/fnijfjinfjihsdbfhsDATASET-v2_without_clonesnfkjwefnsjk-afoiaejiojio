//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_X 10
#define MAX_Y 10

struct cell {
    int x;
    int y;
};

struct cell grid[MAX_X][MAX_Y];

int manhattan_distance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void dijkstra(int start_x, int start_y, int end_x, int end_y) {
    int dist[MAX_X][MAX_Y];
    int visited[MAX_X][MAX_Y];
    int queue[MAX_X][MAX_Y];

    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            dist[i][j] = INT_MAX;
            visited[i][j] = 0;
            queue[i][j] = 0;
        }
    }

    dist[start_x][start_y] = 0;
    queue[start_x][start_y] = 1;

    while (1) {
        int i, j;
        int min_dist;
        int min_index;

        for (i = 0; i < MAX_X; i++) {
            for (j = 0; j < MAX_Y; j++) {
                if (!visited[i][j] && queue[i][j]) {
                    min_dist = INT_MAX;
                    min_index = -1;

                    for (int k = 0; k < MAX_X; k++) {
                        for (int l = 0; l < MAX_Y; l++) {
                            if (!visited[k][l]) {
                                int distance = manhattan_distance(i, j, k, l);
                                if (distance < min_dist) {
                                    min_dist = distance;
                                    min_index = (i * MAX_X + j) * MAX_Y + k * MAX_X + l;
                                }
                            }
                        }
                    }

                    if (min_dist == INT_MAX) {
                        break;
                    }

                    visited[i][j] = 1;
                    queue[i][j] = 0;

                    for (int k = 0; k < MAX_X; k++) {
                        for (int l = 0; l < MAX_Y; l++) {
                            if (!visited[k][l]) {
                                int distance = manhattan_distance(i, j, k, l);
                                if (distance < dist[k][l]) {
                                    dist[k][l] = distance;
                                    queue[k][l] = min_index;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (min_index == -1) {
            break;
        }

        int x = min_index / MAX_Y;
        int y = min_index % MAX_Y;

        printf("(%d, %d) -> (%d, %d)\n", start_x, start_y, x, y);
        start_x = x;
        start_y = y;
    }
}

int main() {
    int start_x = 0;
    int start_y = 0;
    int end_x = 4;
    int end_y = 3;

    dijkstra(start_x, start_y, end_x, end_y);

    return 0;
}