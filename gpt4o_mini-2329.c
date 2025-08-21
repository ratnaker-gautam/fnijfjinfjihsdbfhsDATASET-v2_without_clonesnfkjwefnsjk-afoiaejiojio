//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX 100
#define INF 999999

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX];
    int count;
} NodeList;

typedef struct {
    Node parent; 
    int g, h, f; 
    int open;
} NodeInfo;

NodeInfo grid[WIDTH][HEIGHT];

Node createNode(int x, int y) {
    Node node;
    node.x = x;
    node.y = y;
    return node;
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addNode(NodeList* list, Node node) {
    list->nodes[list->count++] = node;
}

int inList(NodeList list, Node node) {
    for (int i = 0; i < list.count; i++) {
        if (list.nodes[i].x == node.x && list.nodes[i].y == node.y) {
            return 1;
        }
    }
    return 0;
}

NodeList getNeighbors(Node current) {
    NodeList neighbors = { .count = 0 };
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};
    
    for (int i = 0; i < 4; i++) {
        Node neighbor = createNode(current.x + dx[i], current.y + dy[i]);
        if (neighbor.x >= 0 && neighbor.x < WIDTH && neighbor.y >= 0 && neighbor.y < HEIGHT) {
            addNode(&neighbors, neighbor);
        }
    }
    return neighbors;
}

void printPath(Node start, Node goal) {
    Node* current = &goal;
    while (current->x != start.x || current->y != start.y) {
        printf("(%d, %d) <- ", current->x, current->y);
        current = &grid[current->x][current->y].parent;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

void aStar(Node start, Node goal) {
    NodeList openList = { .count = 0 };
    addNode(&openList, start);
    
    memset(grid, 0, sizeof(grid));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].g = INF;
            grid[i][j].h = INF;
            grid[i][j].f = INF;
            grid[i][j].open = 0;
        }
    }
    
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].h;
    
    while (openList.count > 0) {
        Node current = openList.nodes[0];
        for (int i = 1; i < openList.count; i++) {
            if (grid[openList.nodes[i].x][openList.nodes[i].y].f < grid[current.x][current.y].f) {
                current = openList.nodes[i];
            }
        }
        
        if (current.x == goal.x && current.y == goal.y) {
            printPath(start, current);
            return;
        }

        NodeList neighbors = getNeighbors(current);
        for (int i = 0; i < neighbors.count; i++) {
            Node neighbor = neighbors.nodes[i];
            int tentative_g = grid[current.x][current.y].g + 1;

            if (tentative_g < grid[neighbor.x][neighbor.y].g) {
                grid[neighbor.x][neighbor.y].parent = current;
                grid[neighbor.x][neighbor.y].g = tentative_g;
                grid[neighbor.x][neighbor.y].h = heuristic(neighbor, goal);
                grid[neighbor.x][neighbor.y].f = grid[neighbor.x][neighbor.y].g + grid[neighbor.x][neighbor.y].h;
                
                if (!inList(openList, neighbor)) {
                    addNode(&openList, neighbor);
                }
            }
        }
        openList.count--;
        openList.nodes[openList.count] = current; // Remove current from open list
    }
    printf("No path found.\n");
}

int main() {
    Node start = createNode(0, 0);
    Node goal = createNode(7, 7);
    
    aStar(start, goal);
    return 0;
}