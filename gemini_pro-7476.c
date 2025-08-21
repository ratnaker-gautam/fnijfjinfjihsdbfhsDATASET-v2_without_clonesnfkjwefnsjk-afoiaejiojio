//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// A 2D array representing the grid
int grid[10][10];

// A linked list representing the path
struct node {
    int x, y;
    struct node *next;
};

// Function to add a node to the path
void add_node(struct node **head, int x, int y) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->x = x;
    new_node->y = y;
    new_node->next = *head;
    *head = new_node;
}

// Function to find the path using A*
struct node *a_star(int start_x, int start_y, int end_x, int end_y) {
    // Create a priority queue
    struct node *open_list = NULL;

    // Add the starting node to the priority queue
    add_node(&open_list, start_x, start_y);

    // Create a closed list
    int closed_list[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            closed_list[i][j] = 0;
        }
    }

    // While the priority queue is not empty
    while (open_list != NULL) {
        // Get the node with the lowest f-score
        struct node *current = open_list;
        for (struct node *node = open_list; node != NULL; node = node->next) {
            if (node->x + node->y < current->x + current->y) {
                current = node;
            }
        }

        // If the current node is the end node, return the path
        if (current->x == end_x && current->y == end_y) {
            return current;
        }

        // Add the current node to the closed list
        closed_list[current->x][current->y] = 1;

        // Remove the current node from the priority queue
        open_list = current->next;

        // For each neighbor of the current node
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // If the neighbor is not in the closed list and is not an obstacle
                if (closed_list[current->x + i][current->y + j] == 0 && grid[current->x + i][current->y + j] != 1) {
                    // Calculate the g-score and h-score of the neighbor
                    int g_score = current->x + current->y + 1;
                    int h_score = end_x - (current->x + i) + end_y - (current->y + j);

                    // Add the neighbor to the priority queue
                    add_node(&open_list, current->x + i, current->y + j);
                }
            }
        }
    }

    // If the path was not found, return NULL
    return NULL;
}

// Function to print the path
void print_path(struct node *head) {
    for (struct node *node = head; node != NULL; node = node->next) {
        printf("(%d, %d)\n", node->x, node->y);
    }
}

int main() {
    // Initialize the grid
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = 0;
        }
    }

    // Set obstacles
    grid[3][3] = 1;
    grid[4][3] = 1;
    grid[5][3] = 1;

    // Find the path
    struct node *path = a_star(0, 0, 9, 9);

    // Print the path
    print_path(path);

    return 0;
}