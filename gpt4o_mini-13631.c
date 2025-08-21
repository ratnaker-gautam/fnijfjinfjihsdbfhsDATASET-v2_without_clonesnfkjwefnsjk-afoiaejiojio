//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define SIZE 10
#define INF 99999999

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[SIZE * SIZE];
    int size;
} NodeList;

typedef struct {
    Node parent;
    int g;
    int h;
    int f;
    bool closed;
    bool open;
} Cell;

Cell grid[SIZE][SIZE];
NodeList openList;

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool inOpenList(NodeList *list, Node n) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == n.x && list->nodes[i].y == n.y) {
            return true;
        }
    }
    return false;
}

bool inClosedList(Node n) {
    return grid[n.x][n.y].closed;
}

void addToOpenList(NodeList *list, Node n) {
    list->nodes[list->size++] = n;
}

void removeFromOpenList(NodeList *list, Node n) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == n.x && list->nodes[i].y == n.y) {
            for (int j = i; j < list->size - 1; j++) {
                list->nodes[j] = list->nodes[j + 1];
            }
            list->size--;
            return;
        }
    }
}

void reconstructPath(Node start, Node goal) {
    Node current = goal;
    while (current.x != start.x || current.y != start.y) {
        printf("Path: (%d, %d)\n", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("Path: (%d, %d)\n", start.x, start.y);
}

void aStar(Node start, Node goal) {
    openList.size = 0;
    addToOpenList(&openList, start);
    
    while (openList.size > 0) {
        Node current = openList.nodes[0];
        for (int i = 1; i < openList.size; i++) {
            if (grid[openList.nodes[i].x][openList.nodes[i].y].f < grid[current.x][current.y].f) {
                current = openList.nodes[i];
            }
        }

        if (current.x == goal.x && current.y == goal.y) {
            reconstructPath(start, goal);
            return;
        }

        removeFromOpenList(&openList, current);
        grid[current.x][current.y].closed = true;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue; // Skip diagonals
                
                Node neighbor = {current.x + dx, current.y + dy};

                if (neighbor.x < 0 || neighbor.x >= SIZE || neighbor.y < 0 || neighbor.y >= SIZE)
                    continue;

                if (inClosedList(neighbor) || grid[neighbor.x][neighbor.y].g == INF)
                    continue;

                int cost = (dx == 0 || dy == 0) ? 10 : 14;
                int tentativeG = grid[current.x][current.y].g + cost;

                if (!inOpenList(&openList, neighbor) || tentativeG < grid[neighbor.x][neighbor.y].g) {
                    grid[neighbor.x][neighbor.y].g = tentativeG;
                    grid[neighbor.x][neighbor.y].h = heuristic(neighbor, goal);
                    grid[neighbor.x][neighbor.y].f = grid[neighbor.x][neighbor.y].g + grid[neighbor.x][neighbor.y].h;
                    grid[neighbor.x][neighbor.y].parent = current;

                    if (!inOpenList(&openList, neighbor)) {
                        addToOpenList(&openList, neighbor);
                    }
                }
            }
        }
    }

    printf("No path found!\n");
}

int main() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j].g = INF;
            grid[i][j].h = INF;
            grid[i][j].f = INF;
            grid[i][j].closed = false;
            grid[i][j].open = false;
            grid[i][j].parent = (Node){-1, -1}; // Not assigned yet
        }
    }

    Node start = {0, 0};
    Node goal = {7, 7};

    grid[start.x][start.y].g = 0;
    aStar(start, goal);

    return 0;
}