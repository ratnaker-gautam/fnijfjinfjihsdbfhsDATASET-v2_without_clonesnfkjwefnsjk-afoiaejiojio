//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the grid

// Directions for moving in the grid
int rowDirections[] = {-1, 1, 0, 0}; 
int colDirections[] = {0, 0, -1, 1};

// Struct to represent a cell in the grid
typedef struct {
    int x;
    int y;
} Cell;

// Struct to represent a node in the path
typedef struct Node {
    Cell cell;
    struct Node *next;
} Node;

// Function prototypes
bool isValid(int grid[N][N], bool visited[N][N], int row, int col);
void printPath(Node *head);
void freePath(Node *head);
Node* createNewNode(int x, int y);
void push(Node **head, int x, int y);
void pathFindingAlgorithm(int grid[N][N], Cell start, Cell end);

// Main function
int main() {
    int grid[N][N] = {
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1, 0, 1, 0, 1, 0},
        {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 0, 0}
    };

    Cell start = {0, 0}; // Starting point (0, 0)
    Cell end = {9, 9}; // Ending point (9, 9)

    pathFindingAlgorithm(grid, start, end);
    
    return 0;
}

// Check if the given cell is valid or not
bool isValid(int grid[N][N], bool visited[N][N], int row, int col) {
    return (row >= 0) && (row < N) && (col >= 0) && (col < N) && 
           (grid[row][col] == 0 && !visited[row][col]);
}

// Print the path
void printPath(Node *head) {
    if (head == NULL) {
        printf("No path found!\n");
        return;
    }
    
    Node *temp = head;
    while (temp) {
        printf("(%d, %d) -> ", temp->cell.x, temp->cell.y);
        temp = temp->next;
    }
    printf("END\n");
}

// Free the allocated path
void freePath(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Create a new node
Node* createNewNode(int x, int y) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->cell.x = x;
    newNode->cell.y = y;
    newNode->next = NULL;
    return newNode;
}

// Push new coordinates onto the path stack
void push(Node **head, int x, int y) {
    Node *newNode = createNewNode(x, y);
    newNode->next = *head;
    *head = newNode;
}

// Pathfinding algorithm (DFS approach)
void pathFindingAlgorithm(int grid[N][N], Cell start, Cell end) {
    bool visited[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = false; // Initialize visited cells
        }
    }

    Node *path = NULL; // Initialize path
    visited[start.x][start.y] = true; // Mark the start cell as visited
    push(&path, start.x, start.y); // Push the start cell on the path stack

    // Stack for DFS
    Cell stack[N * N];
    int top = -1;
    stack[++top] = start;

    while (top != -1) {
        Cell current = stack[top--];

        if (current.x == end.x && current.y == end.y) {
            push(&path, current.x, current.y); // Push the end cell on the path
            printPath(path); // Print the path
            freePath(path); // Free the path
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newRow = current.x + rowDirections[i];
            int newCol = current.y + colDirections[i];

            if (isValid(grid, visited, newRow, newCol)) {
                visited[newRow][newCol] = true;
                stack[++top] = (Cell){newRow, newCol}; // Push new cell onto stack
                push(&path, newRow, newCol); // Push new cell on the path
            }
        }
    }
    
    printf("No path found from start to end.\n");
    freePath(path); // Free the path if no valid path found
}