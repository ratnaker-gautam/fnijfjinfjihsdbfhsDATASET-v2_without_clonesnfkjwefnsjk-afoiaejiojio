//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: systematic
#include <stdio.h>
#include <stdbool.h>

// Define the structure for the nodes
typedef struct {
    int x;
    int y;
    int g;
    int h;
    bool visited;
} Node;

// Function to calculate the Manhattan distance between two points
int manhattanDistance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Function to calculate the total distance from a start node to a goal node
int totalDistance(Node start, Node goal) {
    return start.g + manhattanDistance(start.x, start.y, goal.x, goal.y);
}

// Function to print the path from the start node to the goal node
void printPath(Node start, Node goal) {
    if (start.x == goal.x && start.y == goal.y) {
        printf("Goal reached!\n");
    } else {
        printf("Start: (%d, %d)\n", start.x, start.y);
        printf("Goal: (%d, %d)\n", goal.x, goal.y);
        printf("Path: ");
        Node current = goal;
        while (current.visited == false) {
            printf("%d, %d ", current.x, current.y);
            current = start;
        }
        printf("\n");
    }
}

// Function to find the optimal path using A* algorithm
void findPath(Node start, Node goal) {
    Node current = goal;
    while (current.visited == false) {
        printf("Expanding node (%d, %d)\n", current.x, current.y);
        if (totalDistance(current, goal) == 0) {
            printPath(start, current);
        } else {
            Node best = start;
            for (int i = 0; i < 8; i++) {
                int dx = i - 4;
                int dy = i - 2;
                int newX = current.x + dx;
                int newY = current.y + dy;
                if (newX < 0 || newX >= 10 || newY < 0 || newY >= 10) {
                    continue;
                }
                Node newNode = {newX, newY, manhattanDistance(current.x, current.y, newX, newY), manhattanDistance(current.x, current.y, newX, newY), false};
                if (newNode.g > best.g + 1 || (newNode.g == best.g + 1 && newNode.h < best.h)) {
                    best = newNode;
                }
            }
            current = best;
        }
        current.visited = true;
    }
}

int main() {
    Node start = {3, 3, 0, 0, false};
    Node goal = {8, 8, 0, 0, false};
    findPath(start, goal);
    return 0;
}