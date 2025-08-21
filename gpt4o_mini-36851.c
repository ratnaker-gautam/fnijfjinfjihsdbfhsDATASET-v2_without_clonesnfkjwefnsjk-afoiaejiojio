//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define OBSTACLE '#'
#define FREE '.'
#define START 'S'
#define GOAL 'G'
#define PATH '*'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int g, h, f;
    struct Node* parent;
} Node;

Node* openList[WIDTH * HEIGHT];
int openListCount = 0;
Node* closedList[WIDTH * HEIGHT];
int closedListCount = 0;
char grid[HEIGHT][WIDTH];

void initializeGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = FREE;
        }
    }
    grid[1][1] = OBSTACLE;
    grid[1][2] = OBSTACLE;
    grid[1][3] = OBSTACLE;
    grid[5][5] = OBSTACLE;
    grid[8][8] = OBSTACLE;
    grid[1][4] = OBSTACLE;
}

void printGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isPointInList(Point p, Node* list[], int size) {
    for (int i = 0; i < size; i++) {
        if (list[i] && list[i]->pos.x == p.x && list[i]->pos.y == p.y) {
            return true;
        }
    }
    return false;
}

Node* createNode(Point pos, Node* parent, int g, int h) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->pos = pos;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->parent = parent;
    return node;
}

void addOpenList(Node* node) {
    openList[openListCount++] = node;
}

Node* popLowestFNode() {
    int lowestIndex = 0;
    for (int i = 1; i < openListCount; i++) {
        if (openList[i]->f < openList[lowestIndex]->f) {
            lowestIndex = i;
        }
    }
    Node* node = openList[lowestIndex];
    openList[lowestIndex] = openList[--openListCount];
    return node;
}

void findPath(Point start, Point goal) {
    addOpenList(createNode(start, NULL, 0, heuristic(start, goal)));

    while (openListCount > 0) {
        Node* current = popLowestFNode();
        if (current->pos.x == goal.x && current->pos.y == goal.y) {
            Node* temp = current;
            while (temp != NULL) {
                grid[temp->pos.y][temp->pos.x] = PATH;
                temp = temp->parent;
            }
            return;
        }

        closedList[closedListCount++] = current;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 && dy == 0) || (abs(dx) == 1 && abs(dy) == 1)) {
                    continue;
                }
                Point neighbor = {current->pos.x + dx, current->pos.y + dy};

                if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT) continue;
                if (grid[neighbor.y][neighbor.x] == OBSTACLE) continue;

                if (isPointInList(neighbor, closedList, closedListCount)) continue;

                int gCost = current->g + 1;
                int hCost = heuristic(neighbor, goal);
                if (!isPointInList(neighbor, openList, openListCount) || gCost < openList[openListCount - 1]->g) {
                    addOpenList(createNode(neighbor, current, gCost, hCost));
                }
            }
        }
    }
    printf("No path found!\n");
}

int main() {
    initializeGrid();
    
    Point start = {0, 0};
    Point goal = {19, 9};
    
    grid[start.y][start.x] = START;
    grid[goal.y][goal.x] = GOAL;

    printf("Initial Grid:\n");
    printGrid();
    
    findPath(start, goal);
    
    printf("\nGrid after pathfinding:\n");
    printGrid();

    return 0;
}