//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20

int maze[MAX_SIZE][MAX_SIZE];

void print_maze(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int is_wall(int x, int y, int size) {
    return maze[x][y] == 1;
}

void random_maze(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            maze[i][j] = 0;
        }
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (maze[i][j] == 0 && (i == 0 || j == 0 || i == size - 1 || j == size - 1)) {
                maze[i][j] = 1;
                for (int k = 0; k < 8; k++) {
                    int x = i + rand() % 2 - 1;
                    int y = j + rand() % 2 - 1;
                    if (x >= 0 && x < size && y >= 0 && y < size &&!is_wall(x, y, size) && maze[x][y] == 0) {
                        maze[x][y] = 1;
                        maze[i][j] = 0;
                    }
                }
            }
        }
    }
}

void print_solution(int size, int start_x, int start_y) {
    int steps = 0;
    int x = start_x;
    int y = start_y;

    while (maze[x][y]!= 1) {
        maze[x][y] = steps + 1;
        steps++;
        if (x == size - 1 && y == size - 1) {
            printf("Solution: %d steps\n", steps);
            return;
        }

        if (x == 0 || y == 0 || x == size - 1 || y == size - 1) {
            x = size - 1 - x;
            y = size - 1 - y;
        } else {
            int x2 = x + rand() % 2 - 1;
            int y2 = y + rand() % 2 - 1;
            if (x2 >= 0 && x2 < size && y2 >= 0 && y2 < size &&!is_wall(x2, y2, size) && maze[x2][y2] == 0) {
                x = x2;
                y = y2;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = MAX_SIZE;

    print_maze(size);

    random_maze(size);

    int start_x = rand() % size;
    int start_y = rand() % size;

    print_maze(size);

    print_solution(size, start_x, start_y);

    return 0;
}