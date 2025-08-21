//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE -1
#define EMPTY 0
#define START 2
#define TARGET 3

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node* nodes;
    int count;
} NodeList;

typedef struct {
    int grid[HEIGHT][WIDTH];
    Node start;
    Node target;
} Grid;

Grid createGrid() {
    Grid g;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            g.grid[i][j] = EMPTY;
        }
    }
    g.start.x = 0; g.start.y = 0;
    g.target.x = WIDTH - 1; g.target.y = HEIGHT - 1;
    g.grid[0][1] = OBSTACLE; g.grid[1][1] = OBSTACLE; g.grid[1][2] = OBSTACLE; // obstacles
    return g;
}

bool isValid(int x, int y, Grid* g) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && g->grid[y][x] != OBSTACLE);
}

double heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

NodeList getNeighbors(Node current, Grid* g) {
    NodeList neighbors;
    neighbors.nodes = (Node*) malloc(4 * sizeof(Node)); // up, down, left, right
    neighbors.count = 0;

    Node directions[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}}; // N, S, W, E

    for (int i = 0; i < 4; i++) {
        Node neighbor = {current.x + directions[i].x, current.y + directions[i].y};
        if (isValid(neighbor.x, neighbor.y, g)) {
            neighbors.nodes[neighbors.count++] = neighbor;
        }
    }

    return neighbors;
}

void freeNodeList(NodeList* list) {
    free(list->nodes);
}

void printGrid(Grid* g) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (g->grid[i][j] == START)
                printf(" S ");
            else if (g->grid[i][j] == TARGET)
                printf(" T ");
            else if (g->grid[i][j] == OBSTACLE)
                printf(" # ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

void aStar(Grid* g) {
    Node openList[100]; // keep we will keep it simple
    int openCount = 0;
    
    Node cameFrom[WIDTH * HEIGHT];
    double gScore[HEIGHT][WIDTH];
    double fScore[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            gScore[i][j] = INFINITY;
            fScore[i][j] = INFINITY;
            cameFrom[i * WIDTH + j] = (Node){-1, -1};
        }
    }
    
    g->grid[g->start.y][g->start.x] = START;
    g->grid[g->target.y][g->target.x] = TARGET;
    
    gScore[g->start.y][g->start.x] = 0;
    fScore[g->start.y][g->start.x] = heuristic(g->start, g->target);
    openList[openCount++] = g->start;

    while (openCount > 0) {
        Node current = openList[0];
        double minF = fScore[current.y][current.x];
        for (int i = 1; i < openCount; i++) {
            if (fScore[openList[i].y][openList[i].x] < minF) {
                minF = fScore[openList[i].y][openList[i].x];
                current = openList[i];
            }
        }
        
        if (current.x == g->target.x && current.y == g->target.y) {
            printf("Path found!\n");
            return;
        }

        // Remove current from openList
        for (int i = 0; i < openCount; i++) {
            if (openList[i].x == current.x && openList[i].y == current.y) {
                openList[i] = openList[--openCount];
                break;
            }
        }
        
        NodeList neighbors = getNeighbors(current, g);
        for (int i = 0; i < neighbors.count; i++) {
            Node neighbor = neighbors.nodes[i];
            double tentativeGScore = gScore[current.y][current.x] + 1; // distance to neighbor is 1

            if (tentativeGScore < gScore[neighbor.y][neighbor.x]) {
                cameFrom[neighbor.y * WIDTH + neighbor.x] = current;
                gScore[neighbor.y][neighbor.x] = tentativeGScore;
                fScore[neighbor.y][neighbor.x] = gScore[neighbor.y][neighbor.x] + heuristic(neighbor, g->target);

                bool inOpenList = false;
                for (int j = 0; j < openCount; j++) {
                    if (openList[j].x == neighbor.x && openList[j].y == neighbor.y) {
                        inOpenList = true;
                        break;
                    }
                }
                if (!inOpenList) {
                    openList[openCount++] = neighbor;
                }
            }
        }
        freeNodeList(&neighbors);
    }
    printf("No path found.\n");
}

int main() {
    Grid g = createGrid();
    printf("Initial Grid:\n");
    printGrid(&g);
    aStar(&g);
    return 0;
}