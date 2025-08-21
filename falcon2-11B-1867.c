//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to calculate manhattan distance between two points
int manhattanDistance(int x1, int y1, int x2, int y2) {
    return (x2 - x1) + (y2 - y1);
}

// Function to perform A* search
bool astarSearch(int startX, int startY, int goalX, int goalY, int gridSize) {
    int currentX = startX;
    int currentY = startY;
    int openList[gridSize][gridSize];
    int closedList[gridSize][gridSize];

    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            openList[i][j] = 1000000;
            closedList[i][j] = -1;
        }
    }

    // Mark the start node as open
    openList[startX][startY] = 0;

    // Mark all other nodes as closed
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            if (i == startX && j == startY)
                continue;
            closedList[i][j] = -1;
        }
    }

    while (currentX!= goalX || currentY!= goalY) {
        // Find the node with the lowest f value
        int minNode = -1;
        int minF = 1000000;
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                if (closedList[i][j] == -1)
                    continue;
                if (openList[i][j] < minF) {
                    minF = openList[i][j];
                    minNode = i * gridSize + j;
                }
            }
        }

        // Mark the current node as closed
        closedList[currentX][currentY] = -1;

        // If the current node is the goal, return true
        if (currentX == goalX && currentY == goalY)
            return true;

        // Check the adjacent cells
        int deltaX = 0;
        int deltaY = 0;
        int adjX = -1;
        int adjY = -1;
        if (currentX > 0 && openList[currentX - 1][currentY] < openList[currentX][currentY]) {
            adjX = currentX - 1;
            deltaX = -1;
        }
        if (currentX < gridSize - 1 && openList[currentX + 1][currentY] < openList[currentX][currentY]) {
            adjX = currentX + 1;
            deltaX = 1;
        }
        if (currentY > 0 && openList[currentX][currentY - 1] < openList[currentX][currentY]) {
            adjY = currentY - 1;
            deltaY = -1;
        }
        if (currentY < gridSize - 1 && openList[currentX][currentY + 1] < openList[currentX][currentY]) {
            adjY = currentY + 1;
            deltaY = 1;
        }

        // If there are adjacent cells to explore, update the open and closed lists
        if (adjX!= -1 || adjY!= -1) {
            openList[currentX][currentY] = 1000000;
            closedList[currentX][currentY] = -1;

            // Update the open and closed lists for the adjacent cells
            if (adjX!= -1) {
                openList[adjX][currentY] += manhattanDistance(currentX, currentY, adjX, currentY);
                closedList[adjX][currentY] = -1;
            }
            if (adjY!= -1) {
                openList[currentX][adjY] += manhattanDistance(currentX, currentY, currentX, adjY);
                closedList[currentX][adjY] = -1;
            }
        }

        // Update the current position
        currentX += deltaX;
        currentY += deltaY;
    }

    return false;
}

int main() {
    int startX = 3;
    int startY = 3;
    int goalX = 6;
    int goalY = 6;
    int gridSize = 7;

    if (astarSearch(startX, startY, goalX, goalY, gridSize))
        printf("Path found!\n");
    else
        printf("No path found.\n");

    return 0;
}