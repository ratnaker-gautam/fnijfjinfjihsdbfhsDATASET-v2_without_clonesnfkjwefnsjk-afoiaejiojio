//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Dimensions of the grid
#define ROWS 10
#define COLS 10

// Coordinates of the source and destination cells
#define SOURCE_ROW 0
#define SOURCE_COL 0
#define DESTINATION_ROW 9
#define DESTINATION_COL 9

// Grid of cells
int grid[ROWS][COLS];

// Queue of cells to be visited
struct Node {
    int row;
    int col;
    struct Node *next;
};

struct Node *head = NULL;
struct Node *tail = NULL;

// Function to create a new node
struct Node *create_node(int row, int col) {
    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    new_node->row = row;
    new_node->col = col;
    new_node->next = NULL;
    return new_node;
}

// Function to add a node to the end of the queue
void enqueue(int row, int col) {
    struct Node *new_node = create_node(row, col);
    if (head == NULL) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
}

// Function to remove a node from the front of the queue
struct Node *dequeue() {
    if (head == NULL) {
        return NULL;
    }
    struct Node *temp = head;
    head = head->next;
    if (head == NULL) {
        tail = NULL;
    }
    return temp;
}

// Function to check if a cell is valid
int is_valid(int row, int col) {
    return (row >= 0 && row < ROWS && col >= 0 && col < COLS && grid[row][col] != 1);
}

// Function to find the shortest path from the source to the destination
int find_path() {
    // Mark the source cell as visited
    grid[SOURCE_ROW][SOURCE_COL] = 2;

    // Add the source cell to the queue
    enqueue(SOURCE_ROW, SOURCE_COL);

    while (head != NULL) {
        // Dequeue the first cell from the queue
        struct Node *current = dequeue();

        // Check if the current cell is the destination
        if (current->row == DESTINATION_ROW && current->col == DESTINATION_COL) {
            return 1;
        }

        // Check the cells adjacent to the current cell
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // Skip the current cell
                if (i == 0 && j == 0) {
                    continue;
                }

                // Check if the adjacent cell is valid
                int row = current->row + i;
                int col = current->col + j;
                if (is_valid(row, col)) {
                    // Mark the adjacent cell as visited
                    grid[row][col] = 2;

                    // Add the adjacent cell to the queue
                    enqueue(row, col);
                }
            }
        }
    }

    // No path found
    return 0;
}

int main() {
    // Initialize the grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }

    // Add obstacles to the grid
    grid[3][3] = 1;
    grid[5][5] = 1;

    // Find the shortest path from the source to the destination
    int found = find_path();

    // Print the grid with the path
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 2) {
                printf("X ");
            } else if (grid[i][j] == 1) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }

    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}