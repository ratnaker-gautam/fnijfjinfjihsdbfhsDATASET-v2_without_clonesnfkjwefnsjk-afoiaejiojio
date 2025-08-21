//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    srand(time(NULL));

    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    maze[y][x] = 0;

    int dx[] = {0, 1, 0, -1};
    int dy[] = {-1, 0, 1, 0};

    while (1) {
        int count = 0;
        for (i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 1) {
                count++;
            }
        }

        if (count > 0) {
            int r = rand() % count;
            for (i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 1) {
                    if (r == 0) {
                        maze[ny][nx] = 0;
                        x = nx;
                        y = ny;
                        break;
                    }
                    r--;
                }
            }
        } else {
            break;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] == 1 ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();

    return 0;
}