//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent; 
    int g;  
    int h;  
    int f;  
    bool walkable; 
} Node;

Node grid[ROW][COL];
bool closedList[ROW][COL];

Point directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // right, down, left, up

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initializeGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].walkable = true;
            grid[i][j].g = 0;
            grid[i][j].h = 0;
            grid[i][j].f = 0;
            grid[i][j].parent.x = -1;
            grid[i][j].parent.y = -1;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j].walkable) {
                printf(". ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

void aStar(Point start, Point end) {
    Node *openList[ROW * COL];
    int openCount = 0;
    openList[openCount++] = &grid[start.x][start.y];
    
    while (openCount > 0) {
        int currentIndex = -1;
        for (int i = 0; i < openCount; i++) {
            if (currentIndex == -1 || openList[i]->f < openList[currentIndex]->f) {
                currentIndex = i;
            }
        }
        
        Node *current = openList[currentIndex];

        if (current->parent.x == end.x && current->parent.y == end.y) {
            printf("Path found!\n");
            return;
        }
        
        openCount--;
        for (int i = currentIndex; i < openCount; i++) {
            openList[i] = openList[i + 1];
        }
        
        closedList[current->parent.x][current->parent.y] = true;

        for (int i = 0; i < 4; i++) {
            Point neighbor = {current->parent.x + directions[i].x, current->parent.y + directions[i].y};
            
            if (neighbor.x < 0 || neighbor.x >= ROW || neighbor.y < 0 || neighbor.y >= COL) {
                continue;
            }
            
            if (!grid[neighbor.x][neighbor.y].walkable || closedList[neighbor.x][neighbor.y]) {
                continue;
            }
            
            int gTentative = current->g + 1;

            if (!openList[neighbor.x][neighbor.y].walkable || 
                (grid[neighbor.x][neighbor.y].g > gTentative)) {
                grid[neighbor.x][neighbor.y].g = gTentative;
                grid[neighbor.x][neighbor.y].h = heuristic(neighbor, end);
                grid[neighbor.x][neighbor.y].f = grid[neighbor.x][neighbor.y].g + grid[neighbor.x][neighbor.y].h;

                grid[neighbor.x][neighbor.y].parent = current->parent;

                if (!openList[neighbor.x][neighbor.y].walkable) {
                    openList[openCount++] = &grid[neighbor.x][neighbor.y];
                }
            }
        }
    }
    
    printf("No path found.\n");
}

int main() {
    initializeGrid();
    
    // Sample obstacle setup
    grid[3][3].walkable = false;
    grid[3][4].walkable = false;
    grid[3][5].walkable = false;

    Point start = {0, 0};
    Point end = {7, 7};

    printf("Grid layout:\n");
    printGrid();
    printf("Starting A* Pathfinding...\n");
    
    aStar(start, end);

    return 0;
}