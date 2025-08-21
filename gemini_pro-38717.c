//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Watson, fetch me some data!
typedef struct {
    int x;
    int y;
    bool visited;
} Location;

// The labyrinth I am trapped within
char maze[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '#', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '.', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '.', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '#', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '.', '#', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// The current location of my esteemed companion
Location watson = {1, 1};

// A list of potential paths to explore
Location path[100];
int pathLength = 0;

// Has Watson found the treasure yet?
bool treasureFound = false;

// Watson's journey through the labyrinth
void findTreasure() {
    printf("My dear Watson, follow me!\n");

    // Has Watson reached a dead end?
    if (maze[watson.y][watson.x] == '#') {
        printf("Alas, Watson, a dead end!\n");
        return;
    }

    // Has Watson found the treasure?
    if (maze[watson.y][watson.x] == 'X') {
        printf("Elementary, my dear Watson! The treasure is ours!\n");
        treasureFound = true;
        return;
    }

    // Mark Watson's current location as visited
    maze[watson.y][watson.x] = '@';

    // Add Watson's current location to the path
    path[pathLength] = watson;
    pathLength++;

    // Explore the path ahead
    findTreasure();

    // If Watson has not found the treasure, backtrack
    if (!treasureFound) {
        pathLength--;
        watson = path[pathLength];
    }
}

int main() {

    findTreasure();

    if (!treasureFound) {
        printf("Perplexing, Watson! The treasure remains elusive.\n");
    }

    return 0;
}