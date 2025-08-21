//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100

// Grid cell
typedef struct {
    int x, y;
    float g, h, f;
    struct {
        int x, y;
    } parent;
} cell;

// Function to get the neighbors of a cell, namely the cells that have a common edge with the cell
int getNeighbors(cell* grid, int x, int y, int size, cell* neighbors) {
    int n = 0;
    if (x > 0) neighbors[n++] = grid[y * size + x - 1];
    if (y > 0) neighbors[n++] = grid[(y - 1) * size + x];
    if (x < size - 1) neighbors[n++] = grid[y * size + x + 1];
    if (y < size - 1) neighbors[n++] = grid[(y + 1) * size + x];

    return n;
}

// Function to calculate the manhattan distance between two cells
float manhattanDistance(cell* a, cell* b) {
    return abs(a->x - b->x) + abs(a->y - b->y);
}

// Function to calculate the euclidean distance between two cells
float euclideanDistance(cell* a, cell* b) {
    return sqrt(pow(a->x - b->x, 2) + pow(a->y - b->y, 2));
}

// Function to compare two cells based on their f-scores
int compareCells(const void* a, const void* b) {
    cell* cellA = (cell*) a;
    cell* cellB = (cell*) b;

    return cellA->f - cellB->f;
}

// Function to find the smallest value of a sorted array
cell* findSmallest(cell* arr, int size) {
    int i;
    cell* smallest = &arr[0];

    for (i = 1; i < size; i++) {
        if (arr[i].f < smallest->f) {
            smallest = &arr[i];
        }
    }

    return smallest;
}

// A* Pathfinding Algorithm
cell* aStar(cell* grid, int size, cell* start, cell* end, float (*distanceFunction)(cell*, cell*)) {
    // Initialize the open and closed lists
    cell* openList[MAX_SIZE];
    cell* closedList[MAX_SIZE];
    int openListSize = 0;
    int closedListSize = 0;

    // Add the start cell to the open list
    openList[openListSize++] = start;

    // While the open list is not empty
    while (openListSize > 0) {
        // Find the cell with the smallest f-score in the open list
        cell* current = findSmallest(openList, openListSize);

        // If the current cell is the end cell, return the end cell
        if (current == end) {
            return current;
        }

        // Move the current cell from the open list to the closed list
        openList[current - grid] = NULL;
        closedList[closedListSize++] = current;

        // Get the neighbors of the current cell
        cell neighbors[4];
        int neighborCount = getNeighbors(grid, current->x, current->y, size, neighbors);

        // For each neighbor of the current cell
        for (int i = 0; i < neighborCount; i++) {
            cell* neighbor = &neighbors[i];

            // If the neighbor is not in the closed list
            if (!strstr(closedList, neighbor)) {
                // Calculate the g-score of the neighbor
                neighbor->g = current->g + 1;

                // Calculate the h-score of the neighbor
                neighbor->h = (*distanceFunction)(neighbor, end);

                // Calculate the f-score of the neighbor
                neighbor->f = neighbor->g + neighbor->h;

                // Set the parent of the neighbor
                neighbor->parent.x = current->x;
                neighbor->parent.y = current->y;

                // Add the neighbor to the open list
                openList[openListSize++] = neighbor;
            }
        }
    }

    // If the end cell is not found, return NULL
    return NULL;
}

int main() {
    // Initialize the grid
    cell grid[100];
    for (int i = 0; i < 100; i++) {
        grid[i].x = i % 10;
        grid[i].y = i / 10;
        grid[i].g = 0;
        grid[i].h = 0;
        grid[i].f = 0;
        grid[i].parent.x = -1;
        grid[i].parent.y = -1;
    }

    // Set the start and end cells
    cell start = {0, 0};
    cell end = {9, 9};

    // Find the path using A* with manhattan distance
    cell* path = aStar(grid, 10, &start, &end, &manhattanDistance);

    // Print the path
    if (path) {
        printf("Path found:\n");

        while (path) {
            printf("(%d, %d)\n", path->x, path->y);
            path = &grid[path->parent.y * 10 + path->parent.x];
        }
    } else {
        printf("Path not found.\n");
    }

    return 0;
}