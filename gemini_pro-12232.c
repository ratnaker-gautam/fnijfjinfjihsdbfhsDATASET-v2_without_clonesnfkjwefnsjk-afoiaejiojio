//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Sherlock's map
char map[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Sherlock's position
int sherlock_x = 1;
int sherlock_y = 1;

// Moriarty's position
int moriarty_x = 8;
int moriarty_y = 8;

// A* search algorithm
int astar() {
    // Create a priority queue
    typedef struct {
        int x;
        int y;
        int g;
        int h;
        int f;
    } node;

    node queue[100];
    int queue_size = 0;

    // Add Sherlock's position to the queue
    node sherlock;
    sherlock.x = sherlock_x;
    sherlock.y = sherlock_y;
    sherlock.g = 0;
    sherlock.h = abs(sherlock_x - moriarty_x) + abs(sherlock_y - moriarty_y);
    sherlock.f = sherlock.g + sherlock.h;
    queue[queue_size++] = sherlock;

    // While the queue is not empty
    while (queue_size > 0) {
        // Get the node with the lowest f-score
        int lowest_f_index = 0;
        for (int i = 1; i < queue_size; i++) {
            if (queue[i].f < queue[lowest_f_index].f) {
                lowest_f_index = i;
            }
        }

        // Remove the node from the queue
        node current = queue[lowest_f_index];
        queue[lowest_f_index] = queue[queue_size - 1];
        queue_size--;

        // If the node is Moriarty's position, return the g-score
        if (current.x == moriarty_x && current.y == moriarty_y) {
            return current.g;
        }

        // Add the node's neighbors to the queue
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // If the neighbor is not a wall or Moriarty's position
                if (map[current.x + i][current.y + j] != '#' && !(current.x + i == moriarty_x && current.y + j == moriarty_y)) {
                    // Create a new node
                    node neighbor;
                    neighbor.x = current.x + i;
                    neighbor.y = current.y + j;
                    neighbor.g = current.g + 1;
                    neighbor.h = abs(neighbor.x - moriarty_x) + abs(neighbor.y - moriarty_y);
                    neighbor.f = neighbor.g + neighbor.h;

                    // Add the neighbor to the queue
                    queue[queue_size++] = neighbor;
                }
            }
        }
    }

    // If the queue is empty, return -1
    return -1;
}

int main() {
    // Find the shortest path from Sherlock to Moriarty
    int path_length = astar();

    // If the path is not found, print an error message
    if (path_length == -1) {
        printf("Sherlock failed to find Moriarty.\n");
        return 1;
    }

    // Otherwise, print the path length
    printf("Sherlock found Moriarty in %d moves.\n", path_length);

    return 0;
}