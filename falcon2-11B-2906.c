//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX_COORD 100

int is_free(int x, int y, int matrix[][MAX_COORD], int size) {
    if (x < 0 || x >= size || y < 0 || y >= size)
        return 0;

    return matrix[x][y];
}

void print_matrix(int matrix[][MAX_COORD], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            printf("%d ", matrix[i][j]);
        printf("\n");
    }
}

int main() {
    int size = 10;
    int matrix[MAX_COORD][MAX_COORD];

    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            matrix[i][j] = 0;

    int start_x = 3;
    int start_y = 3;
    int goal_x = 8;
    int goal_y = 8;
    int cost = 1;

    int cost_so_far[MAX_COORD][MAX_COORD];
    int g_score[MAX_COORD][MAX_COORD];
    int f_score[MAX_COORD][MAX_COORD];

    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++) {
            cost_so_far[i][j] = 10000;
            g_score[i][j] = 10000;
            f_score[i][j] = 10000;
        }

    f_score[start_x][start_y] = 0;

    int open_set[MAX_COORD][MAX_COORD];
    int closed_set[MAX_COORD][MAX_COORD];

    int x, y, d;
    int i = 0, j = 0, k;

    open_set[start_x][start_y] = 1;

    while (i < size * size) {
        for (j = 0; j < size * size; j++) {
            if (open_set[x][y] == 1) {
                closed_set[x][y] = 1;

                if (x == goal_x && y == goal_y) {
                    printf("Goal found at (%d, %d) with cost %d\n", x, y, cost);
                    return 0;
                }

                for (d = -1; d <= 1; d++) {
                    if (is_free(x + d, y, matrix, size) == 1) {
                        if (f_score[x + d][y] > f_score[x][y] + cost) {
                            f_score[x + d][y] = f_score[x][y] + cost;
                            cost_so_far[x + d][y] = cost_so_far[x][y] + cost;
                            g_score[x + d][y] = cost_so_far[x + d][y];
                            open_set[x + d][y] = 1;
                        }
                    }
                }

                for (d = -1; d <= 1; d++) {
                    if (is_free(x - d, y, matrix, size) == 1) {
                        if (f_score[x - d][y] > f_score[x][y] + cost) {
                            f_score[x - d][y] = f_score[x][y] + cost;
                            cost_so_far[x - d][y] = cost_so_far[x][y] + cost;
                            g_score[x - d][y] = cost_so_far[x - d][y];
                            open_set[x - d][y] = 1;
                        }
                    }
                }

                for (d = -1; d <= 1; d++) {
                    if (is_free(x, y - d, matrix, size) == 1) {
                        if (f_score[x][y - d] > f_score[x][y] + cost) {
                            f_score[x][y - d] = f_score[x][y] + cost;
                            cost_so_far[x][y - d] = cost_so_far[x][y] + cost;
                            g_score[x][y - d] = cost_so_far[x][y - d];
                            open_set[x][y - d] = 1;
                        }
                    }
                }

                for (d = -1; d <= 1; d++) {
                    if (is_free(x, y + d, matrix, size) == 1) {
                        if (f_score[x][y + d] > f_score[x][y] + cost) {
                            f_score[x][y + d] = f_score[x][y] + cost;
                            cost_so_far[x][y + d] = cost_so_far[x][y] + cost;
                            g_score[x][y + d] = cost_so_far[x][y + d];
                            open_set[x][y + d] = 1;
                        }
                    }
                }
            }
        }

        x = open_set[x][y]? x : 0;
        y = open_set[x][y]? y : 0;
        if (open_set[x][y] == 1) {
            i++;
        }
    }

    print_matrix(cost_so_far, size);
    return 0;
}