//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];
int start_x, start_y;
int end_x, end_y;

void create_maze(int x, int y) {
    int count = 0;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int rnd = rand() % 4;

    while (count < 100) {
        int dx = directions[rnd][0];
        int dy = directions[rnd][1];
        int nx = x + dx;
        int ny = y + dy;

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 1) {
            maze[y][x] = 1;
            create_maze(nx, ny);
        } else {
            maze[y][x] = 0;
        }

        rnd = rand() % 4;
        count++;
    }
}

void generate_maze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    create_maze(0, 0);
    create_maze(HEIGHT - 1, WIDTH - 1);

    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;

    maze[start_y][start_x] = 2;
    maze[end_y][end_x] = 3;
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else if (maze[i][j] == 2) {
                printf("S ");
            } else if (maze[i][j] == 3) {
                printf("E ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();

    return 0;
}