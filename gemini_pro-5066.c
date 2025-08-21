//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Define the map size
#define MAP_WIDTH 10
#define MAP_HEIGHT 10

// Define the starting and ending points
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// Define the map
int map[MAP_WIDTH][MAP_HEIGHT] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the directions
int directions[4][2] = {
    {-1, 0},  // Up
    {0, 1},   // Right
    {1, 0},   // Down
    {0, -1}   // Left
};

// Define the queue
typedef struct queue_node {
    int x;
    int y;
    struct queue_node *next;
} queue_node;

queue_node *queue_front = NULL;
queue_node *queue_rear = NULL;

// Enqueue a node
void enqueue(int x, int y) {
    queue_node *new_node = malloc(sizeof(queue_node));
    new_node->x = x;
    new_node->y = y;
    new_node->next = NULL;

    if (queue_rear == NULL) {
        queue_front = new_node;
        queue_rear = new_node;
    } else {
        queue_rear->next = new_node;
        queue_rear = new_node;
    }
}

// Dequeue a node
queue_node *dequeue() {
    if (queue_front == NULL) {
        return NULL;
    }

    queue_node *temp = queue_front;
    queue_front = queue_front->next;

    if (queue_front == NULL) {
        queue_rear = NULL;
    }

    return temp;
}

// Check if a node is valid
int is_valid(int x, int y) {
    if (x < 0 || x >= MAP_WIDTH) {
        return 0;
    }

    if (y < 0 || y >= MAP_HEIGHT) {
        return 0;
    }

    if (map[x][y] == 1) {
        return 0;
    }

    return 1;
}

// Find the path using BFS
void bfs() {
    int visited[MAP_WIDTH][MAP_HEIGHT];

    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            visited[i][j] = 0;
        }
    }

    enqueue(START_X, START_Y);
    visited[START_X][START_Y] = 1;

    while (queue_front != NULL) {
        queue_node *current = dequeue();

        if (current->x == END_X && current->y == END_Y) {
            break;
        }

        for (int i = 0; i < 4; i++) {
            int next_x = current->x + directions[i][0];
            int next_y = current->y + directions[i][1];

            if (is_valid(next_x, next_y) && !visited[next_x][next_y]) {
                enqueue(next_x, next_y);
                visited[next_x][next_y] = 1;
            }
        }
    }

    // Print the path
    int path[MAP_WIDTH][MAP_HEIGHT];

    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            path[i][j] = 0;
        }
    }

    int x = END_X;
    int y = END_Y;

    while (x != START_X || y != START_Y) {
        path[x][y] = 1;

        for (int i = 0; i < 4; i++) {
            int next_x = x + directions[i][0];
            int next_y = y + directions[i][1];

            if (is_valid(next_x, next_y) && visited[next_x][next_y] && path[next_x][next_y] == 0) {
                x = next_x;
                y = next_y;
                break;
            }
        }
    }

    path[START_X][START_Y] = 1;

    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }
}

int main() {
    bfs();

    return 0;
}