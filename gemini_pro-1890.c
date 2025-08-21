//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int maze[HEIGHT][WIDTH];

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generate_maze() {
    srand(time(NULL));

    int visited[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            visited[i][j] = 0;
        }
    }

    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    visited[y][x] = 1;

    int directions[4] = {0, 1, 2, 3};

    while (1) {
        int num_directions = 4;
        for (int i = 0; i < 4; i++) {
            int direction = directions[i];
            int nx = x + (direction % 2 == 0 ? direction - 1 : 0);
            int ny = y + (direction % 2 == 1 ? direction - 2 : 0);
            if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT || visited[ny][nx]) {
                num_directions--;
                directions[i] = directions[num_directions];
            }
        }

        if (num_directions == 0) {
            break;
        }

        int direction = directions[rand() % num_directions];
        int nx = x + (direction % 2 == 0 ? direction - 1 : 0);
        int ny = y + (direction % 2 == 1 ? direction - 2 : 0);

        maze[y][x] = 0;
        maze[ny][nx] = 0;

        x = nx;
        y = ny;

        visited[y][x] = 1;
    }
}

int main() {
    init_maze();
    generate_maze();
    print_maze();

    return 0;
}