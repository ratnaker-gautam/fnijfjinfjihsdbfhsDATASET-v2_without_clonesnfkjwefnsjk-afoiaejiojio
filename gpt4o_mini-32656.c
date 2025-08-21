//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define N 5 // Size of the grid
#define OPEN_LIST_CAPACITY 100 // Capacity of the open list

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[OPEN_LIST_CAPACITY];
    int size;
} OpenList;

typedef struct {
    int cameFrom[N][N];
    int gScore[N][N];
    int fScore[N][N];
} PathfindingData;

int isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N);
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initializeData(PathfindingData *data) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            data->cameFrom[i][j] = -1; // -1 indicates no parent
            data->gScore[i][j] = INT_MAX; // Set to infinity
            data->fScore[i][j] = INT_MAX; // Set to infinity
        }
    }
}

void addToOpenList(OpenList *openList, Point point) {
    if (openList->size < OPEN_LIST_CAPACITY) {
        openList->points[openList->size++] = point;
    }
}

Point popLowest(OpenList *openList, PathfindingData *data) {
    int minIndex = -1;
    int minFScore = INT_MAX;

    for (int i = 0; i < openList->size; i++) {
        int fScore = data->fScore[openList->points[i].x][openList->points[i].y];
        if (fScore < minFScore) {
            minFScore = fScore;
            minIndex = i;
        }
    }
    
    Point lowestPoint = openList->points[minIndex];
    
    // Remove the lowest point
    for (int i = minIndex; i < openList->size - 1; i++) {
        openList->points[i] = openList->points[i + 1];
    }
    openList->size--;

    return lowestPoint;
}

void reconstructPath(PathfindingData *data, Point current) {
    // Start from the current point and go back to the parent points
    printf("Path: ");
    while (current.x != -1 && current.y != -1) {
        printf("(%d, %d) ", current.x, current.y);
        int parentX = data->cameFrom[current.x][current.y];
        int parentY = data->cameFrom[current.y][current.x];
        current.x = parentX;
        current.y = parentY;
    }
    printf("\n");
}

void aStar(Point start, Point goal, int grid[N][N]) {
    OpenList openList = { .size = 0 };
    PathfindingData data;
    initializeData(&data);

    data.gScore[start.x][start.y] = 0;
    data.fScore[start.x][start.y] = heuristic(start, goal);
    addToOpenList(&openList, start);
    
    while (openList.size > 0) {
        Point current = popLowest(&openList, &data);

        if (current.x == goal.x && current.y == goal.y) {
            reconstructPath(&data, current);
            return;
        }

        // Check the 4 possible directions (up, down, left, right)
        Point directions[4] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
        
        for (int i = 0; i < 4; i++) {
            Point neighbor = { current.x + directions[i].x, current.y + directions[i].y };
            if (isValid(neighbor.x, neighbor.y) && grid[neighbor.x][neighbor.y] == 0) { // Travelable
                int tentativeGScore = data.gScore[current.x][current.y] + 1;

                if (tentativeGScore < data.gScore[neighbor.x][neighbor.y]) {
                    data.cameFrom[neighbor.x][neighbor.y] = current.x * N + current.y; // Store parent
                    data.gScore[neighbor.x][neighbor.y] = tentativeGScore;
                    data.fScore[neighbor.x][neighbor.y] = tentativeGScore + heuristic(neighbor, goal);
                    
                    // Add to open list if not already present
                    int alreadyInOpenList = 0;
                    for (int j = 0; j < openList.size; j++) {
                        if (openList.points[j].x == neighbor.x && openList.points[j].y == neighbor.y) {
                            alreadyInOpenList = 1;
                            break;
                        }
                    }
                    if (!alreadyInOpenList) {
                        addToOpenList(&openList, neighbor);
                    }
                }
            }
        }
    }

    printf("Path not found!\n");
}

int main() {
    int grid[N][N] = {
        { 0, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 0, 0, 1, 0 },
        { 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 0 },
    };

    Point start = { 0, 0 }; // Starting point
    Point goal = { 4, 2 };  // Goal point

    aStar(start, goal, grid);

    return 0;
}