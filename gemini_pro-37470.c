//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int grid[WIDTH][HEIGHT];

void create_maze();
void print_maze();
int is_safe(int, int);

int main()
{
    create_maze();
    print_maze();
    return 0;
}

void create_maze()
{
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = rand() % 2;
            }
        }
    }
}

void print_maze()
{
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int is_safe(int x, int y)
{
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y] == 0);
}