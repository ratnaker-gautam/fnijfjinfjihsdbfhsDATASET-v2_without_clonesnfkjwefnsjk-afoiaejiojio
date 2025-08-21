//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Global Variables
int grid[10][10] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int cost[10][10] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void initialize_cost(int x, int y) {
    if (x == 0 || y == 0 || x == 9 || y == 9) {
        cost[x][y] = 1;
    } else {
        cost[x][y] = 2;
    }
}

void print_grid(int grid[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void print_cost(int cost[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", cost[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int x1 = 3;
    int y1 = 2;
    int x2 = 7;
    int y2 = 5;

    printf("Heuristic: %d\n", heuristic(x1, y1, x2, y2));

    initialize_cost(x1, y1);
    initialize_cost(x2, y2);

    print_grid(grid);
    print_cost(cost);

    printf("Searching...\n");

    int x, y;
    int distance = 0;

    int start = 0;
    int goal = 9;

    int visited[10][10] = {0};

    int current_node = 0;

    while (current_node!= 9 && visited[current_node][current_node] == 0) {
        visited[current_node][current_node] = 1;

        if (current_node == start) {
            distance += cost[current_node][current_node];
        } else {
            int lowest_cost = 10000;

            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    if (grid[i][j] == 0 && visited[i][j] == 0 && cost[i][j] < lowest_cost) {
                        lowest_cost = cost[i][j];
                        current_node = i;
                        x = i;
                        y = j;
                    }
                }
            }
        }

        if (current_node == goal) {
            printf("Found the goal!\n");
            break;
        }

        int x_direction = 0;
        int y_direction = 0;

        if (x + 1 < 10 && grid[x + 1][y] == 0) {
            x_direction = 1;
        }
        if (x - 1 >= 0 && grid[x - 1][y] == 0) {
            x_direction = -1;
        }
        if (y + 1 < 10 && grid[x][y + 1] == 0) {
            y_direction = 1;
        }
        if (y - 1 >= 0 && grid[x][y - 1] == 0) {
            y_direction = -1;
        }

        if (x_direction!= 0 || y_direction!= 0) {
            if (x_direction == 1) {
                x += 1;
            }
            if (x_direction == -1) {
                x -= 1;
            }
            if (y_direction == 1) {
                y += 1;
            }
            if (y_direction == -1) {
                y -= 1;
            }

            visited[x][y] = 1;

            if (x == start && y == goal) {
                distance += cost[x][y];
            }

            initialize_cost(x, y);
            cost[x][y] = distance;

            if (x == goal && y == goal) {
                printf("Found the goal!\n");
                break;
            }

            if (x == 9 && y == 9) {
                printf("Found the goal!\n");
                break;
            }

            print_grid(grid);
            print_cost(cost);
        }
    }

    printf("Total distance: %d\n", distance);

    return 0;
}