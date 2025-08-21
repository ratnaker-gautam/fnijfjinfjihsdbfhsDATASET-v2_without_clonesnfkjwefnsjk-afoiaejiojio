//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10
#define INF 99999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int cost;
    int heuristic;
} Node;

int grid[MAX][MAX];
int dist[MAX][MAX];
Point parent[MAX][MAX];
bool visited[MAX][MAX];

const int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // Right, Down, Left, Up

void initializeGrid() {
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            grid[i][j] = 0; // 0 represents passable terrain
}

void placeObstacles(int obstacles) {
    for (int i = 0; i < obstacles; i++) {
        int x = rand() % MAX;
        int y = rand() % MAX;
        if (grid[x][y] == 0) {
            grid[x][y] = 1; // 1 represents an obstacle
        }
    }
}

int isPassable(Point p) {
    return (p.x >= 0 && p.x < MAX && p.y >= 0 && p.y < MAX && grid[p.x][p.y] == 0);
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void aStar(Point start, Point goal) {
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++) {
            dist[i][j] = INF;
            visited[i][j] = false;
        }

    dist[start.x][start.y] = 0;

    Node queue[MAX*MAX];
    int front = 0, rear = 0;
    queue[rear++] = (Node){start, 0, heuristic(start, goal)};
    
    while (front < rear) {
        Node current = queue[front++];
        
        if (current.point.x == goal.x && current.point.y == goal.y) {
            printf("Path found from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
            Point p = goal;
            while (p.x != start.x || p.y != start.y) {
                printf("(%d, %d) <- ", p.x, p.y);
                p = parent[p.x][p.y];
            }
            printf("(%d, %d)\n", start.x, start.y);
            return;
        }

        for (int i = 0; i < 4; i++) {
            Point neighbor = {current.point.x + directions[i][0], current.point.y + directions[i][1]};
            
            if (isPassable(neighbor) && !visited[neighbor.x][neighbor.y]) {
                int newCost = dist[current.point.x][current.point.y] + 1;
                if (newCost < dist[neighbor.x][neighbor.y]) {
                    dist[neighbor.x][neighbor.y] = newCost;
                    parent[neighbor.x][neighbor.y] = current.point;

                    // Insert the neighbor into the queue based on the cost + heuristic
                    queue[rear++] = (Node){neighbor, newCost, newCost + heuristic(neighbor, goal)};
                }
            }
        }
        visited[current.point.x][current.point.y] = true;
    }

    printf("No path found from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
}

void printGrid() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (grid[i][j] == 1)
                printf("# ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initializeGrid();
    placeObstacles(15); // Place 15 obstacles

    Point start = {0, 0};
    Point goal = {MAX - 1, MAX - 1};

    printf("Grid Layout:\n");
    printGrid();

    aStar(start, goal);

    return 0;
}