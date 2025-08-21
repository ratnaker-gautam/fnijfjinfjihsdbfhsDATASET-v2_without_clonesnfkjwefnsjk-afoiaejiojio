//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 21
#define WIDTH 41

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void create_maze(int x, int y) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int count = 0;
    int dx, dy;

    while (count < 4) {
        dx = directions[count][0] + x;
        dy = directions[count][1] + y;

        if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT &&!visited[dy][dx]) {
            maze[y][x] |= (1 << count);
            visited[dy][dx] = 1;
            create_maze(dx, dy);
            count++;
        } else {
            count++;
        }
    }
}

void print_maze() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] & 1)
                printf("#");
            else if (maze[i][j] & 2)
                printf("*");
            else if (maze[i][j] & 4)
                printf("+");
            else if (maze[i][j] & 8)
                printf("-");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;

    create_maze(start_x, start_y);

    print_maze();

    return 0;
}