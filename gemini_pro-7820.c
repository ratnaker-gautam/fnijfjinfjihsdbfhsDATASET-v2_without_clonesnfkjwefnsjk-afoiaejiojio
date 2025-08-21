//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: lively
// Embark on a whimsical adventure with this C Pathfinding Odyssey!

#include <stdio.h>
#include <stdlib.h>

// Define our world: a grid of enchanted realms
#define GRID_SIZE 10
char grid[GRID_SIZE][GRID_SIZE];

// Establish the types of terrain our hero may encounter
typedef enum {
    OPEN,
    WALL,
    START,
    END
} TerrainType;

// A queue of coordinates, guiding our hero's path
typedef struct {
    int x;
    int y;
} Coordinate;

// Initialize our world with an arbitrary map
void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() % 10) < 5 ? WALL : OPEN; // Randomly generate obstacles
        }
    }
    grid[0][0] = START; // Set the starting point
    grid[GRID_SIZE - 1][GRID_SIZE - 1] = END; // Set the destination
}

// Display the grid, revealing the hero's progress
void showGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            switch (grid[i][j]) {
                case OPEN:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case START:
                    printf("S");
                    break;
                case END:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

// Explore the grid using the Breadth-First Search (BFS) algorithm
int bfs(Coordinate start, Coordinate end) {
    // Initialize a queue for our BFS exploration
    Coordinate queue[GRID_SIZE * GRID_SIZE];
    int head = 0, tail = 0;

    // Enqueue the starting position
    queue[tail++] = start;

    // Initialize distance to infinity for all grid cells
    int distance[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            distance[i][j] = -1;
        }
    }

    // Mark the starting point with distance 0
    distance[start.x][start.y] = 0;

    // Explore the grid until the queue is empty or the destination is found
    while (head != tail) {
        // Dequeue the next coordinate to explore
        Coordinate current = queue[head++];

        // If we've reached the destination, return the distance to it
        if (current.x == end.x && current.y == end.y) {
            return distance[current.x][current.y];
        }

        // Explore all adjacent cells that are open and haven't been visited yet
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int x = current.x + dx, y = current.y + dy;
                if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] != WALL && distance[x][y] == -1) {
                    // Mark the adjacent cell as visited and enqueue it for exploration
                    distance[x][y] = distance[current.x][current.y] + 1;
                    queue[tail++] = (Coordinate) { x, y };
                }
            }
        }
    }

    // If the destination was not found, return -1
    return -1;
}

int main() {
    // Create our enchanting world
    initializeGrid();

    // Display the initial grid
    printf("Our whimsical world:\n");
    showGrid();

    // Embark on the pathfinding journey
    Coordinate start = { 0, 0 }, end = { GRID_SIZE - 1, GRID_SIZE - 1 };
    int distance = bfs(start, end);

    // Reveal the hero's triumphant path or lament their failure
    if (distance != -1) {
        printf("Huzzah! The hero has found the path to the enchanted realm, a mere %d steps away!\n", distance);
    } else {
        printf("Alas, the hero's quest has ended in disappointment; no path could be found.\n");
    }

    return 0;
}