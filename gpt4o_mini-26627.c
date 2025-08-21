//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define INF 1000000

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int gScore;  // cost from start to current point
    int hScore;  // heuristic cost from current point to end
    int fScore;  // total cost
    bool open;   // is the node in the open list
} Node;

Node grid[WIDTH][HEIGHT];

void initializeGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].point.x = i;
            grid[i][j].point.y = j;
            grid[i][j].gScore = INF;
            grid[i][j].hScore = INF;
            grid[i][j].fScore = INF;
            grid[i][j].open = false;
        }
    }
}

bool isValid(Point p) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT);
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void findPath(Point start, Point end) {
    grid[start.x][start.y].gScore = 0;
    grid[start.x][start.y].hScore = heuristic(start, end);
    grid[start.x][start.y].fScore = grid[start.x][start.y].hScore;
    grid[start.x][start.y].open = true;

    Point directions[] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // Right, Down, Left, Up

    while (true) {
        int minFscore = INF;
        Point current = { -1, -1 };

        // Find node with minimum fScore
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (grid[i][j].open && grid[i][j].fScore < minFscore) {
                    minFscore = grid[i][j].fScore;
                    current = grid[i][j].point;
                }
            }
        }

        if (current.x == -1) {
            printf("No path found to your beloved.\n");
            return; // No valid path exists
        }

        if (current.x == end.x && current.y == end.y) {
            printf("Found a path to your beloved!\n");
            return; // Path found
        }

        grid[current.x][current.y].open = false;

        for (int i = 0; i < 4; i++) {
            Point neighbor = { current.x + directions[i].x, current.y + directions[i].y };

            if (isValid(neighbor)) {
                int tentativeGScore = grid[current.x][current.y].gScore + 1;

                if (tentativeGScore < grid[neighbor.x][neighbor.y].gScore) {
                    grid[neighbor.x][neighbor.y].gScore = tentativeGScore;
                    grid[neighbor.x][neighbor.y].hScore = heuristic(neighbor, end);
                    grid[neighbor.x][neighbor.y].fScore = grid[neighbor.x][neighbor.y].gScore + grid[neighbor.x][neighbor.y].hScore;
                    grid[neighbor.x][neighbor.y].open = true;
                }
            }
        }
    }
}

int main() {
    initializeGrid();

    // Start and End points of our path
    Point start = {0, 0};   // The Lovers begin their journey 
    Point end = {9, 9};     // Their hearts long to be together

    printf("Two lovers begin the journey...\n");
    findPath(start, end);
    
    return 0;
}