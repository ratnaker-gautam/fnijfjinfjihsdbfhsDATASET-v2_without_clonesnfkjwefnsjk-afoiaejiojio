//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int dist;
} Node;

int isSafe(int maze[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1);
}

void printPath(Point path[], int pathIndex) {
    printf("Path:\n");
    for (int i = 0; i <= pathIndex; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

void findShortestPath(int maze[ROW][COL], Point start, Point end) {
    if (maze[start.x][start.y] == 0 || maze[end.x][end.y] == 0) {
        printf("No path as one of the points is blocked.\n");
        return;
    }

    bool visited[ROW][COL] = {false};
    visited[start.x][start.y] = true;

    Node queue[ROW * COL];
    int front = -1, rear = -1;

    queue[++rear] = (Node){.point = start, .dist = 0};
    int found = 0;

    Point parent[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            parent[i][j] = (Point){-1, -1};
        }
    }
    
    int rowNbr[] = {-1, 1, 0, 0}; // Up, Down, Left, Right
    int colNbr[] = {0, 0, -1, 1};

    while (front != rear) {
        Node current = queue[++front];
        
        if (current.point.x == end.x && current.point.y == end.y) {
            found = 1;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int newX = current.point.x + rowNbr[i];
            int newY = current.point.y + colNbr[i];

            if (isSafe(maze, newX, newY) && !visited[newX][newY]) {
                visited[newX][newY] = true;
                parent[newX][newY] = current.point;
                queue[++rear] = (Node){.point = {newX, newY}, .dist = current.dist + 1};
            }
        }
    }

    if (found) {
        Point path[ROW * COL];
        int pathIndex = 0;
        Point curr = end;

        while (curr.x != -1 && curr.y != -1) {
            path[pathIndex++] = curr;
            curr = parent[curr.x][curr.y];
        }

        for (int i = pathIndex - 1; i >= 0; i--) {
            printf("(%d, %d) ", path[i].x, path[i].y);
        }
        printf("\n");

    } else {
        printf("No path found.\n");
    }
}

int main() {
    int maze[ROW][COL] = {
        {1, 0, 1, 1, 0},
        {1, 1, 0, 1, 1},
        {0, 1, 0, 0, 1},
        {1, 1, 1, 1, 0},
        {0, 0, 1, 1, 1}
    };

    Point start = {0, 0}; // Starting point
    Point end = {4, 4};   // Ending point

    printf("Starting Point: (%d, %d)\n", start.x, start.y);
    printf("Ending Point: (%d, %d)\n", end.x, end.y);
    
    findShortestPath(maze, start, end);

    return 0;
}