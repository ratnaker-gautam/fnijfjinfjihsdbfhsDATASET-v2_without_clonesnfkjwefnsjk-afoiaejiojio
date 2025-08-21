//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX 100

// Structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Function prototypes
void initializeGrid(int grid[WIDTH][HEIGHT]);
void printGrid(int grid[WIDTH][HEIGHT], Cell start, Cell target);
void dijkstra(int grid[WIDTH][HEIGHT], Cell start, Cell target);
int isValid(int x, int y);
void addToQueue(Cell* queue, int* size, Cell cell);
Cell removeFromQueue(Cell* queue, int* size);

int main() {
    int grid[WIDTH][HEIGHT];
    Cell start = {0, 0};
    Cell target = {WIDTH - 1, HEIGHT - 1};

    initializeGrid(grid);
    printGrid(grid, start, target);

    printf("Finding shortest path...\n");
    dijkstra(grid, start, target);

    return 0;
}

// Function to initialize the grid with random weights
void initializeGrid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 10 + 1; // weights from 1 to 10
        }
    }
}

// Function to print the grid
void printGrid(int grid[WIDTH][HEIGHT], Cell start, Cell target) {
    printf("Grid:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == start.y && j == start.x) {
                printf(" S "); // Start
            } else if (i == target.y && j == target.x) {
                printf(" T "); // Target
            } else {
                printf("%2d ", grid[j][i]); // Cell weight
            }
        }
        printf("\n");
    }
}

// Function to perform Dijkstra's algorithm
void dijkstra(int grid[WIDTH][HEIGHT], Cell start, Cell target) {
    int dist[WIDTH][HEIGHT];
    bool visited[WIDTH][HEIGHT];
    Cell prev[WIDTH][HEIGHT];
    Cell queue[MAX];
    int size = 0;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            dist[i][j] = INT_MAX;
            visited[i][j] = false;
            prev[i][j] = (Cell) {-1, -1};
        }
    }

    dist[start.x][start.y] = 0;
    addToQueue(queue, &size, start);

    while (size > 0) {
        Cell current = removeFromQueue(queue, &size);
        if (visited[current.x][current.y]) continue;
        visited[current.x][current.y] = true;

        // If we reached the target
        if (current.x == target.x && current.y == target.y) {
            printf("Shortest path distance: %d\n", dist[target.x][target.y]);
            break;
        }

        // Explore neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) != abs(dy)) { // Only orthogonal movements
                    int nx = current.x + dx;
                    int ny = current.y + dy;

                    if (isValid(nx, ny) && !visited[nx][ny]) {
                        int newDist = dist[current.x][current.y] + grid[nx][ny];
                        if (newDist < dist[nx][ny]) {
                            dist[nx][ny] = newDist;
                            prev[nx][ny] = current;
                            addToQueue(queue, &size, (Cell) {nx, ny});
                        }
                    }
                }
            }
        }
    }

    // Print the path
    Cell path[WIDTH * HEIGHT];
    int pathSize = 0;
    for (Cell at = target; at.x != -1 && at.y != -1; at = prev[at.x][at.y]) {
        path[pathSize++] = at;
    }
    printf("Path:\n");
    for (int i = pathSize - 1; i >= 0; i--) {
        printf(" (%d, %d)", path[i].x, path[i].y);
    }
    printf("\n");
}

// Function to check if coordinates are valid
int isValid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

// Function to add a cell to the queue
void addToQueue(Cell* queue, int* size, Cell cell) {
    queue[(*size)++] = cell;
}

// Function to remove a cell from the queue
Cell removeFromQueue(Cell* queue, int* size) {
    Cell minCell = queue[0];
    int minIndex = 0;

    for (int i = 1; i < *size; i++) {
        if (minCell.x > queue[i].x || (minCell.x == queue[i].x && minCell.y > queue[i].y)) {
            minCell = queue[i];
            minIndex = i;
        }
    }

    for (int i = minIndex; i < *size - 1; i++) {
        queue[i] = queue[i + 1];
    }
    (*size)--;

    return minCell;
}