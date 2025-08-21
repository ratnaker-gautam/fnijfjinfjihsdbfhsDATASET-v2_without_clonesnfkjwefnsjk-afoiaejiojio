//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAP_WIDTH  10
#define MAP_HEIGHT 10

typedef struct {
    int x, y;
} Point;

// Map of the world
char map[MAP_HEIGHT][MAP_WIDTH] = {
    "########",
    "#......##",
    "#..#...##",
    "#..#...##",
    "#..#...##",
    "#..#...##",
    "#..#...##",
    "#..#...##",
    "########"
};

// Queue for storing points to visit
Point queue[MAP_WIDTH * MAP_HEIGHT];
int queue_front = 0;
int queue_back = 0;

// Array to store the distance to each point
int distance[MAP_WIDTH * MAP_HEIGHT];

// Function to add a point to the queue
void enqueue(Point point) {
    queue[queue_back] = point;
    queue_back++;
}

// Function to remove a point from the queue
Point dequeue() {
    Point point = queue[queue_front];
    queue_front++;
    return point;
}

// Function to check if a point is in the queue
int in_queue(Point point) {
    for (int i = queue_front; i < queue_back; i++) {
        if (queue[i].x == point.x && queue[i].y == point.y) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a point is valid
int is_valid(Point point) {
    if (point.x < 0 || point.x >= MAP_WIDTH) {
        return 0;
    }
    if (point.y < 0 || point.y >= MAP_HEIGHT) {
        return 0;
    }
    if (map[point.y][point.x] == '#') {
        return 0;
    }
    return 1;
}

// Function to find the shortest path from a starting point to an ending point
int find_path(Point start, Point end) {
    // Initialize the distance array
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        distance[i] = -1;
    }

    // Add the starting point to the queue
    enqueue(start);

    // Mark the starting point as having a distance of 0
    distance[start.y * MAP_WIDTH + start.x] = 0;

    // While the queue is not empty
    while (queue_front < queue_back) {
        // Get the next point from the queue
        Point point = dequeue();

        // If the point is the ending point
        if (point.x == end.x && point.y == end.y) {
            // Return the distance to the ending point
            return distance[point.y * MAP_WIDTH + point.x];
        }

        // Get the neighbors of the point
        Point neighbors[] = {
            {point.x - 1, point.y},
            {point.x + 1, point.y},
            {point.x, point.y - 1},
            {point.x, point.y + 1}
        };

        // For each neighbor
        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];

            // If the neighbor is valid and not already in the queue
            if (is_valid(neighbor) && !in_queue(neighbor)) {
                // Add the neighbor to the queue
                enqueue(neighbor);

                // Mark the neighbor as having a distance of one more than the current point
                distance[neighbor.y * MAP_WIDTH + neighbor.x] = distance[point.y * MAP_WIDTH + point.x] + 1;
            }
        }
    }

    // If no path was found, return -1
    return -1;
}

int main() {
    // Get the starting and ending points
    Point start = {0, 0};
    Point end = {MAP_WIDTH - 1, MAP_HEIGHT - 1};

    // Find the shortest path from the starting point to the ending point
    int distance = find_path(start, end);

    // If a path was found, print the distance
    if (distance != -1) {
        printf("The shortest path from (%d, %d) to (%d, %d) is %d\n", start.x, start.y, end.x, end.y, distance);
    } else {
        printf("No path found\n");
    }

    return 0;
}