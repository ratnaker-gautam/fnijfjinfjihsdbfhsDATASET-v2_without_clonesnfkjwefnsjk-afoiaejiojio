//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define PATH_COST 10
#define DIAGONAL_COST 14

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[GRID_SIZE * GRID_SIZE];
    int size;
} NodeList;

typedef struct {
    Node parent;
    int gCost, hCost, fCost;
    bool isOpen;
    bool isClosed;
} NodeData;

NodeData grid[GRID_SIZE][GRID_SIZE];

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].gCost = 0;
            grid[i][j].hCost = 0;
            grid[i][j].fCost = 0;
            grid[i][j].isOpen = false;
            grid[i][j].isClosed = false;
            grid[i][j].parent.x = -1;
            grid[i][j].parent.y = -1;
        }
    }
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenList(NodeList *openList, Node node) {
    openList->nodes[openList->size++] = node;
}

bool isInList(NodeList *list, Node node) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

NodeList getNeighbors(Node current) {
    NodeList neighbors = { .size = 0 };
    Node moves[] = {
        { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 },
        { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 }
    };
    
    for (int i = 0; i < 8; i++) {
        Node newNode = { current.x + moves[i].x, current.y + moves[i].y };
        if (newNode.x >= 0 && newNode.y >= 0 && newNode.x < GRID_SIZE && newNode.y < GRID_SIZE) {
            neighbors.nodes[neighbors.size++] = newNode;
        }
    }
    
    return neighbors;
}

void aStar(Node start, Node goal) {
    NodeList openList = { .size = 0 };
    
    grid[start.x][start.y].gCost = 0;
    grid[start.x][start.y].hCost = heuristic(start, goal);
    grid[start.x][start.y].fCost = grid[start.x][start.y].gCost + grid[start.x][start.y].hCost;
    grid[start.x][start.y].isOpen = true;
    
    addToOpenList(&openList, start);
    
    while (openList.size > 0) {
        int currentIndex = 0;
        for (int i = 1; i < openList.size; i++) {
            if (grid[openList.nodes[i].x][openList.nodes[i].y].fCost < 
                grid[openList.nodes[currentIndex].x][openList.nodes[currentIndex].y].fCost) {
                currentIndex = i;
            }
        }
        
        Node current = openList.nodes[currentIndex];
        
        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found!\n");
            return;
        }
        
        openList.nodes[currentIndex] = openList.nodes[--openList.size];
        grid[current.x][current.y].isClosed = true;
        
        NodeList neighbors = getNeighbors(current);
        for (int i = 0; i < neighbors.size; i++) {
            Node neighbor = neighbors.nodes[i];
            if (grid[neighbor.x][neighbor.y].isClosed) {
                continue;
            }
            
            int gCost = grid[current.x][current.y].gCost + (abs(current.x - neighbor.x) + abs(current.y - neighbor.y) == 2 ? DIAGONAL_COST : PATH_COST);
            if (!grid[neighbor.x][neighbor.y].isOpen || gCost < grid[neighbor.x][neighbor.y].gCost) {
                grid[neighbor.x][neighbor.y].gCost = gCost;
                grid[neighbor.x][neighbor.y].hCost = heuristic(neighbor, goal);
                grid[neighbor.x][neighbor.y].fCost = grid[neighbor.x][neighbor.y].gCost + grid[neighbor.x][neighbor.y].hCost;
                grid[neighbor.x][neighbor.y].parent = current;
                
                if (!grid[neighbor.x][neighbor.y].isOpen) {
                    grid[neighbor.x][neighbor.y].isOpen = true;
                    addToOpenList(&openList, neighbor);
                }
            }
        }
    }
    
    printf("No path found.\n");
}

void printPath(Node node) {
    if (node.x == -1 && node.y == -1) return;
    printPath(grid[node.x][node.y].parent);
    printf("-> (%d, %d) ", node.x, node.y);
}

int main() {
    initializeGrid();
    
    Node start = { 0, 0 };
    Node goal = { 7, 6 };
    
    aStar(start, goal);
    
    if (grid[goal.x][goal.y].gCost != 0) {
        printf("Path: ");
        printPath(goal);
        printf("\n");
    }
    
    return 0;
}