//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define GRID_SIZE 10
#define OBSTACLES 15

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    float f, g, h;
} Node;

char grid[GRID_SIZE][GRID_SIZE];
Node nodes[GRID_SIZE][GRID_SIZE];

// Function prototypes
void initGrid();
void placeObstacles();
void printGrid(Point hero, Point target);
float heuristic(Point a, Point b);
bool isValid(Point p);
bool isDestination(Point p, Point target);
void aStar(Point start, Point target);

int main() {
    Point hero = {0, 0};
    Point treasure = {GRID_SIZE - 1, GRID_SIZE - 1};

    initGrid();
    placeObstacles();
    printGrid(hero, treasure);
    
    aStar(hero, treasure);

    return 0;
}

void initGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
            nodes[i][j].f = nodes[i][j].g = nodes[i][j].h = 0;
        }
    }
}

void placeObstacles() {
    srand(time(NULL));
    for (int i = 0; i < OBSTACLES; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if ((x != 0 || y != 0) && (x != GRID_SIZE - 1 || y != GRID_SIZE - 1)) {
            grid[x][y] = '#';
        }
    }
}

void printGrid(Point hero, Point target) {
    printf("\nGrid Representation:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == hero.x && j == hero.y) {
                printf("H ");
            } else if (i == target.x && j == target.y) {
                printf("T ");
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

float heuristic(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

bool isValid(Point p) {
    return (p.x >= 0 && p.x < GRID_SIZE && p.y >= 0 && p.y < GRID_SIZE && grid[p.x][p.y] != '#');
}

bool isDestination(Point p, Point target) {
    return (p.x == target.x && p.y == target.y);
}

void aStar(Point start, Point target) {
    bool closedList[GRID_SIZE][GRID_SIZE] = {false};
    Point openList[GRID_SIZE * GRID_SIZE];
    int openCount = 0;

    nodes[start.x][start.y].g = 0;
    nodes[start.x][start.y].h = heuristic(start, target);
    nodes[start.x][start.y].f = nodes[start.x][start.y].g + nodes[start.x][start.y].h;
    nodes[start.x][start.y].parent = start;

    openList[openCount++] = start;

    while (openCount > 0) {
        Point current = openList[0];
        for (int i = 1; i < openCount; i++) {
            if (nodes[openList[i].x][openList[i].y].f < nodes[current.x][current.y].f) {
                current = openList[i];
            }
        }

        if (isDestination(current, target)) {
            printf("\nPath found!\n");
            return;
        }

        for (int i = 0; i < openCount; i++) {
            if (openList[i].x == current.x && openList[i].y == current.y) {
                openList[i] = openList[--openCount]; // Remove from open list
                break;
            }
        }

        closedList[current.x][current.y] = true;

        Point neighbors[4] = {
            {current.x - 1, current.y}, // Up
            {current.x + 1, current.y}, // Down
            {current.x, current.y - 1}, // Left
            {current.x, current.y + 1}  // Right
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];

            if (isValid(neighbor) && !closedList[neighbor.x][neighbor.y]) {
                float newG = nodes[current.x][current.y].g + 1; // Assume cost from current to neighbor is 1
                if (newG < nodes[neighbor.x][neighbor.y].g || nodes[neighbor.x][neighbor.y].g == 0) {
                    nodes[neighbor.x][neighbor.y].g = newG;
                    nodes[neighbor.x][neighbor.y].h = heuristic(neighbor, target);
                    nodes[neighbor.x][neighbor.y].f = nodes[neighbor.x][neighbor.y].g + nodes[neighbor.x][neighbor.y].h;
                    nodes[neighbor.x][neighbor.y].parent = current;
                    
                    bool isInOpenList = false;
                    for (int j = 0; j < openCount; j++) {
                        if (openList[j].x == neighbor.x && openList[j].y == neighbor.y) {
                            isInOpenList = true;
                            break;
                        }
                    }
                    if (!isInOpenList) {
                        openList[openCount++] = neighbor;
                    }
                }
            }
        }
    }
    printf("No path found.\n");
}