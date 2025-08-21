//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <math.h>

int map[21][21];
int start_x, start_y, end_x, end_y;
int path[21][21];
int path_length;

void generate_map() {
    int i, j;
    for (i = 0; i < 21; i++) {
        for (j = 0; j < 21; j++) {
            map[i][j] = rand() % 2;
        }
    }
    start_x = 0;
    start_y = 0;
    end_x = 20;
    end_y = 20;
}

void print_map() {
    int i, j;
    for (i = 0; i < 21; i++) {
        for (j = 0; j < 21; j++) {
            if (map[i][j] == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

void print_path() {
    int i, j;
    for (i = 0; i < 21; i++) {
        for (j = 0; j < 21; j++) {
            if (path[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

void find_path(int x, int y) {
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    int i, j, k;
    path[x][y] = 1;
    path_length++;
    if (x == end_x && y == end_y) {
        return;
    }
    for (i = 0; i < 4; i++) {
        k = (i + 2) % 4;
        if (dx[i]!= 0 && dy[k]!= 0) {
            int nx = x + dx[i];
            int ny = y + dy[k];
            if (nx >= 0 && nx < 21 && ny >= 0 && ny < 21 && map[nx][ny] == 0) {
                find_path(nx, ny);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    print_map();
    find_path(start_x, start_y);
    print_path();
    printf("Path length: %d\n", path_length);
    return 0;
}