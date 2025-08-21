//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 10

int grid[SIZE][SIZE];
bool visited[SIZE][SIZE];

void print_grid()
{
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y)
{
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE && !visited[x][y] && grid[x][y] != 0;
}

bool find_path(int x, int y, int dest_x, int dest_y)
{
    if (x == dest_x && y == dest_y) {
        return true;
    }

    visited[x][y] = true;

    if (is_valid(x + 1, y) && find_path(x + 1, y, dest_x, dest_y)) {
        return true;
    }

    if (is_valid(x - 1, y) && find_path(x - 1, y, dest_x, dest_y)) {
        return true;
    }

    if (is_valid(x, y + 1) && find_path(x, y + 1, dest_x, dest_y)) {
        return true;
    }

    if (is_valid(x, y - 1) && find_path(x, y - 1, dest_x, dest_y)) {
        return true;
    }

    visited[x][y] = false;

    return false;
}

int main()
{
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 10;
        }
    }

    print_grid();

    int start_x, start_y, dest_x, dest_y;

    printf("Enter start coordinates (x, y): ");
    scanf("%d %d", &start_x, &start_y);

    printf("Enter destination coordinates (x, y): ");
    scanf("%d %d", &dest_x, &dest_y);

    if (find_path(start_x, start_y, dest_x, dest_y)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}