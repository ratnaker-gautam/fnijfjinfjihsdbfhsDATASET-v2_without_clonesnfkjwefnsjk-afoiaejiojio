//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int rows = 10;
    int columns = 10;
    int start_x = 5;
    int start_y = 5;
    int end_x = 10;
    int end_y = 10;

    int maze[rows][columns];
    int visited[rows][columns];

    srand(time(NULL));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            maze[i][j] = rand() % 2;
            visited[i][j] = 0;
        }
    }

    maze[start_x][start_y] = 1;
    visited[start_x][start_y] = 1;

    int current_x = start_x;
    int current_y = start_y;

    while (current_x!= end_x || current_y!= end_y) {
        int random_x = rand() % columns;
        int random_y = rand() % rows;

        if (maze[random_x][random_y] == 0 &&!visited[random_x][random_y]) {
            maze[current_x][current_y] = 0;
            maze[random_x][random_y] = 1;
            visited[random_x][random_y] = 1;
            current_x = random_x;
            current_y = random_y;
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}