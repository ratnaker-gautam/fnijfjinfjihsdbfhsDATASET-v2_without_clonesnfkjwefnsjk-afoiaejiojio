//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define WIDTH 41
#define HEIGHT 21

typedef struct {
    bool visited;
} Cell;

void maze_generate(int x, int y) {
    Cell grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].visited = false;
        }
    }

    srand(time(NULL));
    int start_x = x, start_y = y;
    grid[x][y].visited = true;

    bool stack[WIDTH * HEIGHT / 2];
    int top = -1;

    stack[++top] = 0;
    grid[x][y].visited = true;

    while (top > -1) {
        int current = stack[top--];
        int current_x = current % WIDTH;
        int current_y = current / WIDTH;

        int next_x[4] = {current_x - 2, current_x + 2, current_x - 2 + 2, current_x + 2 + 2};
        int next_y[4] = {current_y, current_y, current_y - 1, current_y - 1};

        for (int i = 0; i < 4; i++) {
            if (next_x[i] >= 0 && next_x[i] < WIDTH && next_y[i] >= 0 && next_y[i] < HEIGHT && !grid[next_x[i]][next_y[i]].visited) {
                int next = next_x[i] + next_y[i] * WIDTH;
                grid[next_x[i]][next_y[i]].visited = true;
                grid[current_x][current_y].visited = true;

                stack[++top] = next;
                break;
            }
        }
    }

    printf("\033[1;1H"); // Move the cursor to the home position

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].visited)
                putchar('#');
            else
                putchar(' ');

            if ((i + j) % 10 == 0)
                putchar('\n');
        }
    }
}

int main() {
    maze_generate(rand() % WIDTH, rand() % HEIGHT);
    return 0;
}