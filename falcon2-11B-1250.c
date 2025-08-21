//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_COORDINATES 100
#define INFINITY 99999

typedef struct node {
    int x;
    int y;
    int f;
} node;

int findShortestPath(node start, node goal, node map[MAX_COORDINATES][MAX_COORDINATES]) {
    // Initialize the map
    for (int i = 0; i < MAX_COORDINATES; i++) {
        for (int j = 0; j < MAX_COORDINATES; j++) {
            map[i][j].x = -1;
            map[i][j].y = -1;
            map[i][j].f = INFINITY;
        }
    }

    // Set the start and goal coordinates
    map[start.x][start.y].x = start.x;
    map[start.x][start.y].y = start.y;
    map[start.x][start.y].f = 0;

    // Create a queue for A* search
    node queue[MAX_COORDINATES * MAX_COORDINATES];
    int front = 0;
    int rear = 0;
    int size = 0;

    queue[rear++] = start;
    map[start.x][start.y].f = 0;

    // Loop until the queue is empty
    while (front < rear) {
        node current = queue[front++];

        // Check if the current node is the goal
        if (current.x == goal.x && current.y == goal.y) {
            return current.f;
        }

        // Explore the neighbors of the current node
        for (int i = -1; i < 2; i++) {
            for (int j = -1; j < 2; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }

                int newX = current.x + i;
                int newY = current.y + j;

                if (newX < 0 || newX >= MAX_COORDINATES || newY < 0 || newY >= MAX_COORDINATES) {
                    continue;
                }

                if (map[newX][newY].x!= -1 && map[newX][newY].y!= -1 && map[newX][newY].f!= INFINITY) {
                    continue;
                }

                // Calculate the tentative f value for the neighbor
                int tentativeF = map[current.x][current.y].f + 1;
                int g = current.f + 1;

                if (map[newX][newY].x!= -1 && map[newX][newY].y!= -1) {
                    tentativeF = map[newX][newY].f + 1;
                }

                if (tentativeF < map[newX][newY].f) {
                    map[newX][newY].f = tentativeF;
                    map[newX][newY].x = newX;
                    map[newX][newY].y = newY;
                }

                // If the neighbor is not in the queue, add it to the queue
                if (map[newX][newY].f!= INFINITY && size < MAX_COORDINATES * MAX_COORDINATES) {
                    queue[rear++] = map[newX][newY];
                    map[newX][newY].f = tentativeF;
                    map[newX][newY].x = newX;
                    map[newX][newY].y = newY;
                    size++;
                }
            }
        }
    }

    return -1;
}

int main() {
    // Define the map
    node map[MAX_COORDINATES][MAX_COORDINATES] = {{0, 0, 0, 0, 0, 0, 0, 0},
                                        {0, 1, 1, 0, 0, 0, 0, 0},
                                        {0, 1, 1, 1, 0, 0, 0, 0},
                                        {0, 0, 1, 1, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0, 0, 0, 0},
                                        {0, 0, 0, 0, 0, 0, 0, 0}};

    // Set the start and goal coordinates
    node start = {0, 0};
    node goal = {6, 6};

    // Find the shortest path using A* search
    int shortestPath = findShortestPath(start, goal, map);

    if (shortestPath == -1) {
        printf("No path found!\n");
    } else {
        printf("Shortest path found: %d\n", shortestPath);
    }

    return 0;
}