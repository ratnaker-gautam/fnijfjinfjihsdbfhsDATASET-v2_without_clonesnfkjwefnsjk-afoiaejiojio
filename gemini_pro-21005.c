//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the map
char map[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

// Define the start and end positions
int startX = 1;
int startY = 1;
int endX = 8;
int endY = 8;

// Function to find the path
bool findPath(int x, int y) {
    // Check if we have reached the end
    if (x == endX && y == endY) {
        return true;
    }

    // Check if we can move in the north direction
    if (map[x - 1][y] != '#') {
        if (findPath(x - 1, y)) {
            return true;
        }
    }

    // Check if we can move in the east direction
    if (map[x][y + 1] != '#') {
        if (findPath(x, y + 1)) {
            return true;
        }
    }

    // Check if we can move in the south direction
    if (map[x + 1][y] != '#') {
        if (findPath(x + 1, y)) {
            return true;
        }
    }

    // Check if we can move in the west direction
    if (map[x][y - 1] != '#') {
        if (findPath(x, y - 1)) {
            return true;
        }
    }

    // If we cannot move in any direction, return false
    return false;
}

// Main function
int main() {
    // Find the path
    if (findPath(startX, startY)) {
        printf("Path found!\n");
    } else {
        printf("Path not found!\n");
    }

    return 0;
}