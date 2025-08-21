//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define N 10  // Dimensions of the grid
#define INF 999999

typedef struct {
    int x, y; // Coordinates
} Point;

typedef struct {
    Point pos;
    int cost;  
} Node;

Node create_node(int x, int y, int cost) {
    Node node;
    node.pos.x = x;
    node.pos.y = y;
    node.cost = cost;
    return node;
}

int is_valid_move(int grid[N][N], int visited[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 0 && !visited[x][y]);
}

void print_grid(int grid[N][N], int visited[N][N], int path[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf(" * ");  // Path taken
            } else if (visited[i][j]) {
                printf(" . ");  // Visited cells
            } else {
                printf(" - ");  // Unvisited cells
            }
        }
        printf("\n");
    }
}

int dijkstra(int grid[N][N], Point start, Point end) {
    int visited[N][N] = {0};
    int cost[N][N];
    Node priority_queue[N * N];
    int front = -1, rear = -1;

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cost[i][j] = INF;

    cost[start.x][start.y] = 0;
    priority_queue[++rear] = create_node(start.x, start.y, 0);

    while (front < rear) {
        front++;
        Node current = priority_queue[front];
        visited[current.pos.x][current.pos.y] = 1;

        if (current.pos.x == end.x && current.pos.y == end.y) {
            return current.cost;  // Return cost to reach the end node
        }

        int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };  // Right, Down, Left, Up

        for (int i = 0; i < 4; i++) {
            int new_x = current.pos.x + directions[i][0];
            int new_y = current.pos.y + directions[i][1];

            if (is_valid_move(grid, visited, new_x, new_y)) {
                int new_cost = current.cost + 1; // Assume cost to every adjacent cell is 1
                if (new_cost < cost[new_x][new_y]) {
                    cost[new_x][new_y] = new_cost;
                    priority_queue[++rear] = create_node(new_x, new_y, new_cost);
                }
            }
        }
    }
    return -1;  // Path not found
}

void fill_path(int grid[N][N], Point start, Point end) {
    int path[N][N] = {0};

    // Reconstruct path (simple backtracking for path marking)
    int x = end.x, y = end.y;
    while (x != start.x || y != start.y) {
        path[x][y] = 1;  // Mark path
        // Simple backtracking logic to find path (not optimal, for demonstration)
        if (x > 0 && grid[x - 1][y] == 0) {
            x--;
        } else if (y > 0 && grid[x][y - 1] == 0) {
            y--;
        } else if (x < N - 1 && grid[x + 1][y] == 0) {
            x++;
        } else if (y < N - 1 && grid[x][y + 1] == 0) {
            y++;
        } else {
            break;
        }
    }
    path[start.x][start.y] = 1; // Mark start point
    print_grid(grid, path, path);
}

int main() {
    int grid[N][N] = {
        {0, 0, 1, 0, 0, 0, 0, 1, 1, 1},
        {0, 0, 1, 0, 1, 1, 0, 0, 0, 0},
        {1, 0, 0, 0, 1, 1, 1, 1, 1, 0},
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 0, 1, 1, 1, 0, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point end = {9, 9};

    int result = dijkstra(grid, start, end);

    if (result != -1) {
        printf("Path found with cost: %d\n", result);
        fill_path(grid, start, end);
    } else {
        printf("No path found.\n");
    }

    return 0;
}