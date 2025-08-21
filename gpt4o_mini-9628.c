//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10  // Define the size of the grid
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

// A structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// A structure to represent each node in the path
typedef struct Node {
    Cell cell;
    struct Node *next;
} Node;

// A class to store our Path details
typedef struct {
    Node *head;
    Node *tail;
} Path;

// A structure to represent the grid
char grid[N][N] = {
    {'S', PATH, PATH, PATH, WALL, PATH, PATH, WALL, PATH, END},
    {WALL, WALL, PATH, WALL, WALL, WALL, PATH, WALL, WALL, WALL},
    {PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH},
    {PATH, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, PATH},
    {PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, PATH},
    {PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, PATH},
    {PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, WALL, WALL},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL}
};

// Function prototypes
void printGrid();
void addToPath(Path *path, Cell cell);
bool isValidCell(int x, int y);
bool findPath(Path *path, Cell current, Cell target);
void freePath(Path *path);

// Main function to run the pathfinding program
int main() {
    Path path;
    path.head = NULL;
    path.tail = NULL;

    Cell start = {0, 0}; // Starting point 'S'
    Cell target = {0, 9}; // Ending point 'E'

    printf("Initial Grid:\n");
    printGrid();

    if (findPath(&path, start, target)) {
        printf("\nPath Found:\n");
        Node *current = path.head;
        while (current) {
            printf("(%d, %d) -> ", current->cell.x, current->cell.y);
            current = current->next;
        }
        printf("End\n");
    } else {
        printf("No Path Found.\n");
    }

    freePath(&path);
    return 0;
}

// Function to print the grid
void printGrid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to add a cell to the path
void addToPath(Path *path, Cell cell) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->cell = cell;
    newNode->next = NULL;

    if (path->tail == NULL) {
        path->head = newNode;
        path->tail = newNode;
    } else {
        path->tail->next = newNode;
        path->tail = newNode;
    }
}

// Function to check if a cell is valid
bool isValidCell(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] != WALL);
}

// Function to find the path using backtracking
bool findPath(Path *path, Cell current, Cell target) {
    if (current.x == target.x && current.y == target.y) {
        addToPath(path, current);
        return true;
    }

    if (!isValidCell(current.x, current.y)) {
        return false;
    }

    // Mark the cell as visited
    grid[current.x][current.y] = WALL;

    // Explore the four possible directions
    Cell directions[] = {{current.x + 1, current.y}, {current.x - 1, current.y}, 
                         {current.x, current.y + 1}, {current.x, current.y - 1}};

    for (int i = 0; i < 4; i++) {
        if (findPath(path, directions[i], target)) {
            addToPath(path, current);
            return true;
        }
    }

    return false;  // Backtrack if no path found
}

// Function to free the allocated path
void freePath(Path *path) {
    Node *current = path->head;
    while (current) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    path->head = NULL;
    path->tail = NULL;
}