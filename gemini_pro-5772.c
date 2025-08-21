//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Romeo and Juliet's world map
char map[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Romeo and Juliet's starting positions
int romeoX = 1;
int romeoY = 1;
int julietX = 8;
int julietY = 8;

// A* pathfinding algorithm
int findPath(int startX, int startY, int endX, int endY) {
    // Create a priority queue to store the open nodes
    typedef struct {
        int x;
        int y;
        int g;  
        int h;  
        int f;  
    } Node;

    int openSize = 100;
    Node open[openSize];
    int openCount = 0;

    // Create a closed set to store the closed nodes
    int closedSize = 100;
    Node closed[closedSize];
    int closedCount = 0;

    // Add the starting node to the open set
    Node startNode;
    startNode.x = startX;
    startNode.y = startY;
    startNode.g = 0;
    startNode.h = abs(endX - startX) + abs(endY - startY);
    startNode.f = startNode.g + startNode.h;
    open[openCount] = startNode;
    openCount++;

    // While the open set is not empty
    while (openCount > 0) {
        // Find the node with the lowest f-score in the open set
        int lowestFIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (open[i].f < open[lowestFIndex].f) {
                lowestFIndex = i;
            }
        }

        // Get the node with the lowest f-score
        Node currentNode = open[lowestFIndex];

        // Remove the node from the open set
        for (int i = lowestFIndex; i < openCount - 1; i++) {
            open[i] = open[i + 1];
        }
        openCount--;

        // Add the node to the closed set
        closed[closedCount] = currentNode;
        closedCount++;

        // Check if the node is the goal node
        if (currentNode.x == endX && currentNode.y == endY) {
            // Return the path
            return currentNode.g;
        }

        // Get the neighbors of the current node
        Node neighbors[4];
        neighbors[0].x = currentNode.x - 1;
        neighbors[0].y = currentNode.y;
        neighbors[1].x = currentNode.x + 1;
        neighbors[1].y = currentNode.y;
        neighbors[2].x = currentNode.x;
        neighbors[2].y = currentNode.y - 1;
        neighbors[3].x = currentNode.x;
        neighbors[3].y = currentNode.y + 1;

        // For each neighbor
        for (int i = 0; i < 4; i++) {
            // Check if the neighbor is valid
            if (neighbors[i].x >= 0 && neighbors[i].x < 10 && neighbors[i].y >= 0 && neighbors[i].y < 10 && map[neighbors[i].x][neighbors[i].y] != '#') {
                // Check if the neighbor is in the closed set
                int found = 0;
                for (int j = 0; j < closedCount; j++) {
                    if (neighbors[i].x == closed[j].x && neighbors[i].y == closed[j].y) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    continue;
                }

                // Calculate the neighbor's g-score
                neighbors[i].g = currentNode.g + 1;

                // Calculate the neighbor's h-score
                neighbors[i].h = abs(endX - neighbors[i].x) + abs(endY - neighbors[i].y);

                // Calculate the neighbor's f-score
                neighbors[i].f = neighbors[i].g + neighbors[i].h;

                // Add the neighbor to the open set
                open[openCount] = neighbors[i];
                openCount++;
            }
        }
    }

    // No path found
    return -1;
}

int main() {
    // Find the path from Romeo to Juliet
    int pathLength = findPath(romeoX, romeoY, julietX, julietY);

    // Print the path length
    if (pathLength == -1) {
        printf("No path found\n");
    } else {
        printf("Path length: %d\n", pathLength);
    }

    return 0;
}