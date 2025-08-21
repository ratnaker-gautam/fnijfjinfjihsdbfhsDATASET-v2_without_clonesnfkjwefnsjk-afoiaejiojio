//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize our grid.
int grid[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Initialize our path.
int path[10][10] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

// Initialize our starting and ending positions.
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// Initialize our queue.
struct Queue {
    int x;
    int y;
    struct Queue *next;
};

struct Queue *head = NULL;
struct Queue *tail = NULL;

// Add a new element to the queue.
void enqueue(int x, int y) {
    struct Queue *new_element = malloc(sizeof(struct Queue));
    new_element->x = x;
    new_element->y = y;
    new_element->next = NULL;

    if (head == NULL) {
        head = new_element;
        tail = new_element;
    } else {
        tail->next = new_element;
        tail = new_element;
    }
}

// Remove an element from the queue.
void dequeue() {
    if (head == NULL) {
        return;
    } else {
        struct Queue *temp = head;
        head = head->next;
        free(temp);
    }
}

// Check if the queue is empty.
int is_empty() {
    return head == NULL;
}

// Check if a position is valid.
int is_valid(int x, int y) {
    return x >= 0 && x < 10 && y >= 0 && y < 10 && grid[x][y] == 0;
}

// Find the best path.
void find_path() {
    // Enqueue the starting position.
    enqueue(start_x, start_y);

    // While the queue is not empty.
    while (!is_empty()) {
        // Dequeue the first element in the queue.
        int x = head->x;
        int y = head->y;
        dequeue();

        // If we have reached the end.
        if (x == end_x && y == end_y) {
            // Backtrack and print the path.
            int path_length = 0;
            while (x != start_x || y != start_y) {
                path[x][y] = 1;
                path_length++;
                // Find the previous position.
                int prev_x = -1;
                int prev_y = -1;
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (i == 0 && j == 0) {
                            continue;
                        }
                        if (is_valid(x + i, y + j) && path[x + i][y + j] == 1) {
                            prev_x = x + i;
                            prev_y = y + j;
                        }
                    }
                }
                // Move to the previous position.
                x = prev_x;
                y = prev_y;
            }
            path[start_x][start_y] = 1;
            path_length++;
            printf("Path length: %d\n", path_length);
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    printf("%d ", path[i][j]);
                }
                printf("\n");
            }
            return;
        }

        // Enqueue all valid neighbors.
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                if (is_valid(x + i, y + j)) {
                    enqueue(x + i, y + j);
                }
            }
        }
    }

    // No path found.
    printf("No path found.\n");
}

// Main function.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Generate a random grid.
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = rand() % 10;
        }
    }

    // Find the path.
    find_path();

    return 0;
}