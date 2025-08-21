//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct node {
    int x;
    int y;
    struct node *parent;
} node;

int main() {
    // Create a 2D array to represent the grid
    int grid[MAX_SIZE][MAX_SIZE];

    // Populate the grid with obstacles
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % 10;
        }
    }

    // Create a start and end node
    node start;
    node end;

    // Set the start and end node positions
    start.x = 0;
    start.y = 0;
    end.x = MAX_SIZE - 1;
    end.y = MAX_SIZE - 1;

    // Create a queue to store the nodes to be visited
    node *queue[MAX_SIZE * MAX_SIZE];
    int head = 0;
    int tail = 0;

    // Add the start node to the queue
    queue[tail++] = &start;

    // While the queue is not empty
    while (head < tail) {
        // Get the next node from the queue
        node *current = queue[head++];

        // Check if the current node is the end node
        if (current->x == end.x && current->y == end.y) {
            // We have found the path!
            break;
        }

        // Add the current node's neighbors to the queue
        // Check the cell to the right, left, up, and down
        if (current->x + 1 < MAX_SIZE && grid[current->x + 1][current->y] == 0) {
            node *right = malloc(sizeof(node));
            right->x = current->x + 1;
            right->y = current->y;
            right->parent = current;
            queue[tail++] = right;
        }

        if (current->x - 1 >= 0 && grid[current->x - 1][current->y] == 0) {
            node *left = malloc(sizeof(node));
            left->x = current->x - 1;
            left->y = current->y;
            left->parent = current;
            queue[tail++] = left;
        }

        if (current->y + 1 < MAX_SIZE && grid[current->x][current->y + 1] == 0) {
            node *up = malloc(sizeof(node));
            up->x = current->x;
            up->y = current->y + 1;
            up->parent = current;
            queue[tail++] = up;
        }

        if (current->y - 1 >= 0 && grid[current->x][current->y - 1] == 0) {
            node *down = malloc(sizeof(node));
            down->x = current->x;
            down->y = current->y - 1;
            down->parent = current;
            queue[tail++] = down;
        }
    }

    // If the queue is empty, then there is no path
    if (head == tail) {
        printf("No path found!\n");
        return 1;
    }

    // Print the path
    node *current = &end;
    while (current != &start) {
        printf("(%d, %d) -> ", current->x, current->y);
        current = current->parent;
    }
    printf("(%d, %d)\n", start.x, start.y);

    return 0;
}