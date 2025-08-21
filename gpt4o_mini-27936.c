//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 10
#define M 10
#define INF 9999

typedef struct {
    int x;
    int y;
    int cost;
    int heuristic;
    int totalCost;
} Node;

char map[N][M] = {
    {'S', '.', '.', '.', '#', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '.', '#', '#', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '#', 'P', '.'},
    {'.', '#', '#', '#', '#', '.', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', 'X', '.', '.'},
    {'.', '#', '#', '#', '#', '#', '#', '#', '#', '.'},
    {'G', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

int goal_x = 2, goal_y = 8;
int start_x = 0, start_y = 0;

Node* createNode(int x, int y, int cost, int heuristic) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->cost = cost;
    node->heuristic = heuristic;
    node->totalCost = cost + heuristic;
    return node;
}

int heuristic(int x, int y) {
    return abs(goal_x - x) + abs(goal_y - y);
}

int isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && map[x][y] != '#');
}

void aStarPathfinding() {
    Node* openList[N * M];
    int openCount = 0;
    int closed[N][M] = {0};

    openList[openCount++] = createNode(start_x, start_y, 0, heuristic(start_x, start_y));

    while (openCount > 0) {
        int minIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i]->totalCost < openList[minIndex]->totalCost) {
                minIndex = i;
            }
        }

        Node* current = openList[minIndex];

        if (current->x == goal_x && current->y == goal_y) {
            printf("Rescue mission succeeded! Hero reached the princess at (%d, %d).\n", goal_x, goal_y);
            return;
        }

        // Move current node to the closed list
        closed[current->x][current->y] = 1;

        // Remove current from open list
        for (int i = minIndex; i < openCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openCount--;

        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // Up, Down, Left, Right
        for (int dir = 0; dir < 4; dir++) {
            int newX = current->x + directions[dir][0];
            int newY = current->y + directions[dir][1];

            if (isValid(newX, newY) && !closed[newX][newY]) {
                int newCost = current->cost + 1;
                int newHeuristic = heuristic(newX, newY);
                
                Node* newNode = createNode(newX, newY, newCost, newHeuristic);
                
                openList[openCount++] = newNode;
            }
        }

        free(current);
    }

    printf("Rescue mission failed! The hero couldn't reach the princess.\n");
}

int main() {
    printf("Welcome to the Hero's Rescue Mission!\n");
    printf("Map layout (S = Start, P = Princess, # = Obstacle):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
    aStarPathfinding();
    return 0;
}