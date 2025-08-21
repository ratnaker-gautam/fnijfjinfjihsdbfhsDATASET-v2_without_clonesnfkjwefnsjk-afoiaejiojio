//Gemma-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

void createMap(int **map, int w, int h) {
    map = (int**)malloc(w * h * sizeof(int));
    for (int i = 0; i < w * h; i++) {
        map[i] = 0;
    }
}

void drawMap(int **map, int w, int h) {
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            printf("%d ", map[y * w + x]);
        }
        printf("\n");
    }
}

void findPath(int **map, int x, int y, int targetX, int targetY) {
    Node* head = NULL;
    Node* tail = NULL;

    map[x][y] = 1;

    if (x == targetX && y == targetY) {
        return;
    }

    // Move right
    if (map[x + 1][y] == 0) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->x = x + 1;
        newNode->y = y;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        findPath(map, newNode->x, newNode->y, targetX, targetY);
    }

    // Move left
    if (map[x - 1][y] == 0) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->x = x - 1;
        newNode->y = y;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        findPath(map, newNode->x, newNode->y, targetX, targetY);
    }

    // Move up
    if (map[x][y + 1] == 0) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->x = x;
        newNode->y = y + 1;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        findPath(map, newNode->x, newNode->y, targetX, targetY);
    }

    // Move down
    if (map[x][y - 1] == 0) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->x = x;
        newNode->y = y - 1;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        findPath(map, newNode->x, newNode->y, targetX, targetY);
    }
}

int main() {
    int map[MAX][MAX] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int targetX = 5;
    int targetY = 5;

    findPath(map, 0, 0, targetX, targetY);

    drawMap(map, MAX, MAX);

    return 0;
}