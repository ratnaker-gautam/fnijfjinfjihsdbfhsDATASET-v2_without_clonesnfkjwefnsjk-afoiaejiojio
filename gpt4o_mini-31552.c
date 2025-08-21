//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 20
#define OBSTACLE '#'
#define PATH ' '
#define START 'S'
#define END 'E'
#define NO_PATH 'N'

typedef struct {
    int x, y;
} Point;

typedef struct Node {
    Point pos;
    struct Node* parent;
    int g; // Cost from start to node
    int h; // Heuristic cost to goal
    int f; // Total cost
} Node;

Node* createNode(int x, int y, Node* parent, int g, int h) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->pos.x = x;
    newNode->pos.y = y;
    newNode->parent = parent;
    newNode->g = g;
    newNode->h = h;
    newNode->f = g + h;
    return newNode;
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance, for the charming urban grids
}

bool isValid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void buildMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < 30) // 30% chance to be an obstacle, because we love challenges!
                maze[i][j] = OBSTACLE;
            else if (i == 1 && j == 1)
                maze[i][j] = START;
            else if (i == HEIGHT - 2 && j == WIDTH - 2)
                maze[i][j] = END;
            else
                maze[i][j] = PATH;
        }
    }
}

void findPath(Node* node, char maze[HEIGHT][WIDTH]) {
    while (node != NULL) {
        maze[node->pos.y][node->pos.x] = '.';
        node = node->parent;
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    buildMaze(maze);
    
    printf("Who's gonna survive this maze? Let's find out!\n");
    printMaze(maze);

    Point start = {1, 1};
    Point end = {WIDTH - 2, HEIGHT - 2};
    Node* openSet[WIDTH * HEIGHT];
    int openCount = 0;

    openSet[openCount++] = createNode(start.x, start.y, NULL, 0, heuristic(start, end));

    Node* currentNode = NULL;

    while (openCount > 0) {
        currentNode = openSet[0]; // Pick the first child for simplicity.
        for (int i = 1; i < openCount; i++) {
            if (openSet[i]->f < currentNode->f) {
                currentNode = openSet[i];
            }
        }

        if (currentNode->pos.x == end.x && currentNode->pos.y == end.y) {
            findPath(currentNode, maze);
            printf("Hooray! We found the path🎉\n");
            break;
        }

        // Remove current node from open set
        for (int i = 0; i < openCount; i++) {
            if (openSet[i] == currentNode) {
                openSet[i] = openSet[--openCount];
                break;
            }
        }

        // Check neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) + abs(dy) != 1) continue; // Only cardinal directions

                int newX = currentNode->pos.x + dx;
                int newY = currentNode->pos.y + dy;

                if (!isValid(newX, newY) || maze[newY][newX] == OBSTACLE) continue;

                Node* neighbor = createNode(newX, newY, currentNode, currentNode->g + 1, heuristic((Point){newX, newY}, end));

                // Check if the neighbor is in the open set
                bool skip = false;
                for (int i = 0; i < openCount; i++) {
                    if (openSet[i]->pos.x == neighbor->pos.x && openSet[i]->pos.y == neighbor->pos.y && openSet[i]->g < neighbor->g) {
                        skip = true;
                        break;
                    }
                }
                if (!skip) {
                    openSet[openCount++] = neighbor; // Add neighbor to open set
                }
            }
        }
    }

    if (currentNode == NULL) {
        printf("No path found...The maze has claimed another victim 🙈\n");
    }

    printf("The maze after our epic journey:\n");
    printMaze(maze);

    return 0;
}