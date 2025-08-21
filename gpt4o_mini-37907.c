//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define OBSTACLE '#'
#define PATH '.'
#define START 'S'
#define END 'E'
#define PLAYER 'P'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int gCost; // Cost from start to node
    int hCost; // Heuristic cost to end
    int fCost; // Total cost
} Node;

// Game elements
char world[HEIGHT][WIDTH];
Position start, end;
bool foundPath = false;

// Function declarations
void initializeWorld();
void printWorld();
void placePlayer(Position playerPos);
void aStarPathfinding();
int heuristic(Position a, Position b);
void reconstructPath(Node *currentNode, Node cameFrom[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));
    initializeWorld();
    
    // Print the initialized world
    printf("Welcome to the Cyberpunk Maze!\n");
    printWorld();
    
    aStarPathfinding();
    
    if (foundPath) {
        printf("Path to the destination successfully found.\n");
    } else {
        printf("No path could be found to the destination.\n");
    }
    return 0;
}

void initializeWorld() {
    memset(world, ' ', sizeof(world));
    // Randomly generate obstacles
    for (int i = 0; i < (WIDTH * HEIGHT) / 4; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (world[y][x] == ' ') {
            world[y][x] = OBSTACLE;
        }
    }

    // Define start and end positions
    start.x = 1; start.y = 1;
    end.x = WIDTH - 2; end.y = HEIGHT - 2;
    world[start.y][start.x] = START;
    world[end.y][end.x] = END;
}

void printWorld() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", world[y][x]);
        }
        printf("\n");
    }
}

void aStarPathfinding() {
    Node cameFrom[HEIGHT][WIDTH];
    bool openSet[HEIGHT][WIDTH] = {false};
    bool closedSet[HEIGHT][WIDTH] = {false};
    
    // Initialize start node
    Node startNode = {start, 0, heuristic(start, end), 0};
    startNode.fCost = startNode.gCost + startNode.hCost;
    
    // Add the start node to open set
    openSet[start.y][start.x] = true;
    
    while (true) {
        // Find node in open set with lowest fCost
        Node currentNode = startNode;
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (openSet[y][x] && (currentNode.fCost > cameFrom[y][x].fCost || (currentNode.fCost == cameFrom[y][x].fCost && cameFrom[y][x].gCost < currentNode.gCost))) {
                    currentNode = cameFrom[y][x];
                }
            }
        }

        // If at the end, reconstruct path
        if (currentNode.pos.x == end.x && currentNode.pos.y == end.y) {
            reconstructPath(&currentNode, cameFrom);
            foundPath = true;
            return;
        }

        // Remove current from open set and add to closed set
        openSet[currentNode.pos.y][currentNode.pos.x] = false;
        closedSet[currentNode.pos.y][currentNode.pos.x] = true;

        // Examine neighbors
        Position neighbors[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            Position neighbor = {currentNode.pos.x + neighbors[i].x, currentNode.pos.y + neighbors[i].y};
            if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT || closedSet[neighbor.y][neighbor.x] || world[neighbor.y][neighbor.x] == OBSTACLE) {
                continue;
            }

            // Calculate tentative gCost
            int tentativeGCost = currentNode.gCost + 1; // Assume cost between neighbors is 1
            if (!openSet[neighbor.y][neighbor.x]) {
                openSet[neighbor.y][neighbor.x] = true;
            } else if (tentativeGCost >= cameFrom[neighbor.y][neighbor.x].gCost) {
                continue;
            }

            // This path is the best so far, record it!
            cameFrom[neighbor.y][neighbor.x].pos = currentNode.pos;
            cameFrom[neighbor.y][neighbor.x].gCost = tentativeGCost;
            cameFrom[neighbor.y][neighbor.x].hCost = heuristic(neighbor, end);
            cameFrom[neighbor.y][neighbor.x].fCost = cameFrom[neighbor.y][neighbor.x].gCost + cameFrom[neighbor.y][neighbor.x].hCost;
        }
    }
}

int heuristic(Position a, Position b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void reconstructPath(Node *currentNode, Node cameFrom[HEIGHT][WIDTH]) {
    Position *temp = &currentNode->pos;
    while (temp->x != start.x || temp->y != start.y) {
        world[temp->y][temp->x] = PATH;
        *temp = cameFrom[temp->y][temp->x].pos;
    }
    placePlayer(start);
}

void placePlayer(Position playerPos) {
    world[playerPos.y][playerPos.x] = PLAYER;
    printWorld();
}