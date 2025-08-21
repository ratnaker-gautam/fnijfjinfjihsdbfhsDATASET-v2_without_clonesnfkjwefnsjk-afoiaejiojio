//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define OPEN 0
#define BLOCKED 1
#define START 'S'
#define GOAL 'G'
#define PATH '*'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    Point cameFrom;
    double gScore;
    double fScore;
} Node;

int grid[HEIGHT][WIDTH] = {
    {OPEN, OPEN, OPEN, OPEN, BLOCKED, OPEN, OPEN, OPEN, OPEN, OPEN},
    {OPEN, BLOCKED, OPEN, BLOCKED, BLOCKED, OPEN, BLOCKED, BLOCKED, OPEN, OPEN},
    {OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, BLOCKED, OPEN, OPEN},
    {BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, OPEN, BLOCKED, BLOCKED, OPEN, BLOCKED},
    {OPEN, OPEN, OPEN, OPEN, BLOCKED, OPEN, OPEN, OPEN, OPEN, OPEN},
    {OPEN, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, OPEN},
    {OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, BLOCKED, OPEN, OPEN, OPEN},
    {OPEN, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, OPEN},
    {OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN},
    {OPEN, OPEN, BLOCKED, BLOCKED, BLOCKED, BLOCKED, BLOCKED, OPEN, BLOCKED, GOAL}
};

Node openSet[WIDTH * HEIGHT];
int openSetCount = 0;

double heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

bool isValid(Point p) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && grid[p.y][p.x] == OPEN);
}

void addToOpenSet(Point pos, Point cameFrom, double gScore, double heuristicCost) {
    Node newNode = {pos, cameFrom, gScore, gScore + heuristicCost};
    openSet[openSetCount++] = newNode;
}

Point aStar(Point start, Point goal) {
    double gScore[HEIGHT][WIDTH];
    double fScore[HEIGHT][WIDTH];
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            gScore[i][j] = INT_MAX;
            fScore[i][j] = INT_MAX;
        }
    }

    gScore[start.y][start.x] = 0;
    fScore[start.y][start.x] = heuristic(start, goal);
    addToOpenSet(start, (Point){-1, -1}, 0, fScore[start.y][start.x]);

    while (openSetCount > 0) {
        // Sort open set by fScore
        for (int i = 0; i < openSetCount - 1; i++) {
            for (int j = 0; j < openSetCount - i - 1; j++) {
                if (openSet[j].fScore > openSet[j+1].fScore) {
                    Node temp = openSet[j];
                    openSet[j] = openSet[j+1];
                    openSet[j+1] = temp;
                }
            }
        }

        Node current = openSet[0];
        if (current.pos.x == goal.x && current.pos.y == goal.y) {
            return current.cameFrom; // return the path
        }

        // Remove from open set
        for (int i = 1; i < openSetCount; i++) {
            openSet[i-1] = openSet[i];
        }
        openSetCount--;

        Point directions[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
        for (int i = 0; i < 4; i++) {
            Point neighbor = {current.pos.x + directions[i].x, current.pos.y + directions[i].y};
            if (!isValid(neighbor)) continue;

            double tentative_gScore = gScore[current.pos.y][current.pos.x] + 1;
            if (tentative_gScore < gScore[neighbor.y][neighbor.x]) {
                gScore[neighbor.y][neighbor.x] = tentative_gScore;
                fScore[neighbor.y][neighbor.x] = gScore[neighbor.y][neighbor.x] + heuristic(neighbor, goal);
                addToOpenSet(neighbor, current.pos, gScore[neighbor.y][neighbor.x], fScore[neighbor.y][neighbor.x]);
            }
        }
    }

    return (Point){-1, -1}; // No path found
}

void displayPath(Point start, Point goal) {
    Point current = goal;
    while (current.x != start.x || current.y != start.y) {
        grid[current.y][current.x] = PATH;
        current = aStar(start, current); // tracing back
    }
    grid[start.y][start.x] = START;
    grid[goal.y][goal.x] = GOAL;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == PATH)
                printf("%c ", '*');
            else if (grid[i][j] == START)
                printf("%c ", 'S');
            else if (grid[i][j] == GOAL)
                printf("%c ", 'G');
            else
                printf(". ");
        }
        printf("\n");
    }
}

int main() {
    Point start = {0, 0};
    Point goal = {9, 9};
    
    displayPath(start, goal);
    return 0;
}