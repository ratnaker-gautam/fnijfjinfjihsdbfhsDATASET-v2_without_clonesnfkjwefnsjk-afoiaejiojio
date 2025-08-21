//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX 100
#define INF 99999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g; // Cost from start to current point
    int h; // Heuristic cost from current point to end
    int f; // Total cost
} Node;

typedef struct {
    Node nodes[MAX];
    int size;
} NodeList;

int grid[MAX][MAX];
bool visited[MAX][MAX];
Point start, end;

NodeList openList;
NodeList closedList;

void initGrid(int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            grid[i][j] = 0; // 0 denotes walkable cell
            visited[i][j] = false; // Not visited
        }
    }
}

void addToOpenList(Point point, int g, int h) {
    Node newNode;
    newNode.point = point;
    newNode.g = g;
    newNode.h = h;
    newNode.f = g + h;
    
    openList.nodes[openList.size++] = newNode;
}

void addToClosedList(Point point) {
    Node closedNode;
    closedNode.point = point;
    closedList.nodes[closedList.size++] = closedNode;
}

bool isInList(NodeList* list, Point point) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].point.x == point.x && list->nodes[i].point.y == point.y) {
            return true;
        }
    }
    return false;
}

int calculateHeuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan Distance
}

bool isValidPoint(Point p, int height, int width) {
    return (p.x >= 0 && p.x < width && p.y >= 0 && p.y < height);
}

void retrievePath(Point current) {
    printf("Path:\n");
    while (!(current.x == start.x && current.y == start.y)) {
        printf("(%d, %d) <- ", current.x, current.y);
        // Logic to find parent node can be added here to retrieve full path
        // For simplicity, we will assume we only display the end point
        break; // Remove this line and add logic to find the parent
    }
    printf("(%d, %d)\n", start.x, start.y);
}

void aStarPathfinding(Point start, Point end, int height, int width) {
    addToOpenList(start, 0, calculateHeuristic(start, end));
    
    while (openList.size > 0) {
        // Find the node with the lowest f in open list
        int lowestIndex = 0;
        for (int i = 1; i < openList.size; i++) {
            if (openList.nodes[i].f < openList.nodes[lowestIndex].f) {
                lowestIndex = i;
            }
        }
        
        Node currentNode = openList.nodes[lowestIndex];
        openList.nodes[lowestIndex] = openList.nodes[--openList.size];
        
        if (currentNode.point.x == end.x && currentNode.point.y == end.y) {
            retrievePath(currentNode.point);
            return;
        }
        
        addToClosedList(currentNode.point);

        // Explore neighbors (up, down, left, right)
        Point neighbors[4] = {{currentNode.point.x, currentNode.point.y - 1}, 
                               {currentNode.point.x, currentNode.point.y + 1}, 
                               {currentNode.point.x - 1, currentNode.point.y}, 
                               {currentNode.point.x + 1, currentNode.point.y}};
        
        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            
            if (isValidPoint(neighbor, height, width) && grid[neighbor.y][neighbor.x] == 0 && !isInList(&closedList, neighbor)) {
                int gCost = currentNode.g + 1;
                int hCost = calculateHeuristic(neighbor, end);
                
                if (!isInList(&openList, neighbor)) {
                    addToOpenList(neighbor, gCost, hCost);
                }
            }
        }
    }

    printf("Path not found!\n");
}

int main() {
    int width = 10, height = 10;
    start = (Point){0, 0};
    end = (Point){9, 9};

    initGrid(width, height);
    
    // Mark impassable cells with 1
    grid[4][4] = 1; grid[4][5] = 1; grid[4][6] = 1; // Example obstacles
    grid[5][4] = 1; grid[6][4] = 1; // More obstacles
    
    aStarPathfinding(start, end, height, width);
    
    return 0;
}