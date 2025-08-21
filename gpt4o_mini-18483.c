//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '*'
#define EMPTY ' '
#define START 'S'
#define END 'E'
#define PATH '.'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g; // Cost from start point
    int h; // Heuristic cost to end point
    int f; // Total cost
    struct Node* parent;
} Node;

Node* createNode(Point point, int g, int h, Node* parent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->point = point;
    newNode->g = g;
    newNode->h = h;
    newNode->f = g + h;
    newNode->parent = parent;
    return newNode;
}

// Function prototypes
void printGrid(char grid[HEIGHT][WIDTH]);
void aStar(char grid[HEIGHT][WIDTH], Point start, Point end);
int heuristic(Point a, Point b);
bool isInList(Node* list[], int size, Point point);
void freeList(Node* list[], int size);

int main() {
    char grid[HEIGHT][WIDTH] = {
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', '*', '*', '*', ' ', '*', '*', '*', '*', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', '*', '*', '*', ' ', '*', '*', '*', '*', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', '*', '*', '*', ' ', '*', '*', '*', 'E', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', '*', '*', ' '},
        {' ', '*', '*', '*', '*', '*', ' ', '*', '*', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'S', '*', '*', '*', '*', '*', '*', '*', '*', ' '}
    };

    printf("Welcome to the Happy A* Pathfinding Adventure!\n");
    printf("Let's find the shortest path from 'S' to 'E'.\n\n");

    printGrid(grid);
    
    Point start = {0, 0}; // Starting position (S)
    Point end = {5, 9};   // Ending position (E)

    aStar(grid, start, end);
    
    return 0;
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void aStar(char grid[HEIGHT][WIDTH], Point start, Point end) {
    Node* openList[WIDTH * HEIGHT];
    Node* closedList[WIDTH * HEIGHT];
    int openListSize = 0;
    int closedListSize = 0;

    openList[openListSize++] = createNode(start, 0, heuristic(start, end), NULL);
    
    while(openListSize > 0) {
        Node* currentNode = openList[0];
        int currentIndex = 0;

        for(int i = 1; i < openListSize; i++) {
            if(openList[i]->f < currentNode->f) {
                currentNode = openList[i];
                currentIndex = i;
            }
        }

        // Move the current node to the closed list
        closedList[closedListSize++] = currentNode;
        openListSize--;
        openList[currentIndex] = openList[openListSize];

        // Check if the end is reached
        if (currentNode->point.x == end.x && currentNode->point.y == end.y) {
            printf("Yay! We found the path to the end point!\n");
            Node* pathNode = currentNode;
            while (pathNode != NULL) {
                if (grid[pathNode->point.y][pathNode->point.x] != 'S' && 
                    grid[pathNode->point.y][pathNode->point.x] != 'E') {
                    grid[pathNode->point.y][pathNode->point.x] = PATH;
                }
                pathNode = pathNode->parent;
            }
            printGrid(grid);
            return;
        }

        // Possible movements: up, down, left, right
        Point movements[4] = {
            {0, -1}, // Up
            {0, 1},  // Down
            {-1, 0}, // Left
            {1, 0}    // Right
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = {currentNode->point.x + movements[i].x, currentNode->point.y + movements[i].y};

            // Check bounds and if the cell is an obstacle
            if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT) {
                continue; 
            }
            if (grid[neighbor.y][neighbor.x] == OBSTACLE) {
                continue; 
            }

            // Calculate costs
            int gCost = currentNode->g + 1;
            int hCost = heuristic(neighbor, end);
            Node* neighborNode = createNode(neighbor, gCost, hCost, currentNode);

            if (isInList(closedList, closedListSize, neighbor)) {
                free(neighborNode);
                continue; 
            }

            if (!isInList(openList, openListSize, neighbor)) {
                openList[openListSize++] = neighborNode; 
            } else {
                for (int j = 0; j < openListSize; j++) {
                    if (openList[j]->point.x == neighbor.x && openList[j]->point.y == neighbor.y && 
                        gCost < openList[j]->g) {
                        openList[j]->g = gCost;
                        openList[j]->h = hCost;
                        openList[j]->f = gCost + hCost;
                        openList[j]->parent = currentNode;
                    }
                }
                free(neighborNode); 
            }
        }
    }

    printf("Oh no! We couldn't find a path to the end point :(\n");
    freeList(openList, openListSize);
    freeList(closedList, closedListSize);
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isInList(Node* list[], int size, Point point) {
    for (int i = 0; i < size; i++) {
        if (list[i]->point.x == point.x && list[i]->point.y == point.y) {
            return true; 
        }
    }
    return false;
}

void freeList(Node* list[], int size) {
    for (int i = 0; i < size; i++) {
        free(list[i]);
    }
}