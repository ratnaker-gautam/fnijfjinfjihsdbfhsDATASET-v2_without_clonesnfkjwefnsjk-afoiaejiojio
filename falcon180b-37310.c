//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

void generate(int maze[SIZE][SIZE]) {
    int x, y, count = 0;
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            if (count % 2 == 0) {
                maze[x][y] = 1;
            } else {
                maze[x][y] = 0;
            }
            count++;
        }
    }
}

void print_maze(int maze[SIZE][SIZE]) {
    int x, y;
    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            if (maze[x][y] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void find_route(int maze[SIZE][SIZE], int x, int y, int dest_x, int dest_y) {
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    int i, nx, ny;
    if (x == dest_x && y == dest_y) {
        printf("Route found!\n");
        return;
    }
    for (i = 0; i < 4; i++) {
        nx = x + dx[i];
        ny = y + dy[i];
        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && maze[nx][ny] == 0) {
            maze[x][y] = 0;
            maze[nx][ny] = 1;
            find_route(maze, nx, ny, dest_x, dest_y);
            maze[nx][ny] = 0;
            maze[x][y] = 1;
        }
    }
}

int main() {
    int maze[SIZE][SIZE];
    int x, y, dest_x, dest_y;
    srand(time(NULL));
    generate(maze);
    printf("Maze generated:\n");
    print_maze(maze);
    printf("Enter starting point (x y): ");
    scanf("%d %d", &x, &y);
    printf("Enter destination point (x y): ");
    scanf("%d %d", &dest_x, &dest_y);
    find_route(maze, x, y, dest_x, dest_y);
    return 0;
}