//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

#define WIDTH 20
#define HEIGHT 20
#define OBSTACLE 1
#define PATH 0
#define START 2
#define GOAL 3
#define UNVISITED -1
#define MAX_NODES 1000

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int count;
} NodeList;

typedef struct {
    int grid[HEIGHT][WIDTH];
    int gScore[HEIGHT][WIDTH];
    int fScore[HEIGHT][WIDTH];
    bool isClosed[HEIGHT][WIDTH];
} AStar;

void initAStar(AStar* astar) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            astar->grid[i][j] = PATH;  // Initialize all as free path
            astar->gScore[i][j] = INT_MAX;  // gScore: cost from start to the current node
            astar->fScore[i][j] = INT_MAX;  // fScore: gScore + heuristic to goal
            astar->isClosed[i][j] = false;  // Nodes that have been considered
        }
    }
}

// Heuristic function - Manhattan Distance
int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

// Add a node to the list
void addNode(NodeList* list, Node node) {
    list->nodes[list->count++] = node;
}

// Check if node is in the list
bool inList(NodeList* list, Node node) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

// Get the Node with the lowest fScore
Node getLowestFNode(NodeList* list, AStar* astar) {
    Node lowestNode = list->nodes[0];
    for (int i = 1; i < list->count; i++) {
        if (astar->fScore[list->nodes[i].y][list->nodes[i].x] < astar->fScore[lowestNode.y][lowestNode.x]) {
            lowestNode = list->nodes[i];
        }
    }
    return lowestNode;
}

// A* Algorithm
bool aStar(AStar* astar, Node start, Node goal) {
    NodeList openSet; 
    openSet.count = 0; 
    addNode(&openSet, start);
    
    astar->gScore[start.y][start.x] = 0;
    astar->fScore[start.y][start.x] = heuristic(start, goal);
    
    while (openSet.count > 0) {
        Node current = getLowestFNode(&openSet, astar);
        
        if (current.x == goal.x && current.y == goal.y) {
            printf("Goal reached!\n");
            return true;  // Path found
        }
        
        // Check if we are safe to proceed
        astar->isClosed[current.y][current.x] = true; 
        for (int i = 0; i < openSet.count; i++) {
            if (openSet.nodes[i].x == current.x && openSet.nodes[i].y == current.y) {
                openSet.nodes[i] = openSet.nodes[--openSet.count]; // Safe remove current node
                break;
            }
        }

        // Explore neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) != abs(dy)) { // No diagonal movements
                    int neighborX = current.x + dx;
                    int neighborY = current.y + dy;
                    Node neighbor = { neighborX, neighborY };
                    
                    if (neighborX >= 0 && neighborX < WIDTH && neighborY >= 0 && neighborY < HEIGHT && 
                        astar->grid[neighborY][neighborX] != OBSTACLE && 
                        !astar->isClosed[neighborY][neighborX]) {
                        
                        int tentativeGScore = astar->gScore[current.y][current.x] + 1; // Always 1 step for neighbor

                        // Check if this path to neighbor is better than any previous one
                        if (tentativeGScore < astar->gScore[neighbor.y][neighbor.x]) {
                            astar->gScore[neighbor.y][neighbor.x] = tentativeGScore;
                            astar->fScore[neighbor.y][neighbor.x] = tentativeGScore + heuristic(neighbor, goal);
                            
                            if (!inList(&openSet, neighbor)) {
                                addNode(&openSet, neighbor); // Safe to add neighbor
                            }
                        }
                    }
                }
            }
        }
    }

    printf("Failed to reach goal.\n");
    return false; // No path found
}

void printGrid(AStar* astar) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (astar->grid[i][j] == OBSTACLE) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    AStar astar;
    initAStar(&astar);

    // Creating obstacles in a paranoid fashion
    for (int i = 5; i < 15; i++) {
        astar.grid[10][i] = OBSTACLE;
    }

    Node start = {1, 1}; 
    Node goal = {18, 18}; 
    astar.grid[start.y][start.x] = START; 
    astar.grid[goal.y][goal.x] = GOAL; 

    printGrid(&astar);
    bool pathFound = aStar(&astar, start, goal);
    
    if (pathFound) {
        printf("Path found from Start to Goal.\n");
    }
    
    return 0;
}