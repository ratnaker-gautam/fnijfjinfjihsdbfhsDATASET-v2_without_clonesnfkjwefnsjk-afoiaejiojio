//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the starting and ending points
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// Define the directions
int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};

// Define the queue
struct queue {
    int x;
    int y;
    struct queue *next;
};

struct queue *head = NULL;
struct queue *tail = NULL;

// Enqueue a new element
void enqueue(int x, int y) {
    struct queue *new_element = (struct queue *)malloc(sizeof(struct queue));
    new_element->x = x;
    new_element->y = y;
    new_element->next = NULL;

    if (head == NULL) {
        head = new_element;
        tail = new_element;
    } else {
        tail->next = new_element;
        tail = new_element;
    }
}

// Dequeue an element
int dequeue(int *x, int *y) {
    if (head == NULL) {
        return 0;
    } else {
        *x = head->x;
        *y = head->y;
        head = head->next;
        if (head == NULL) {
            tail = NULL;
        }
        return 1;
    }
}

// Check if a cell is valid
int is_valid(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == 0;
}

// Find the shortest path from the starting point to the ending point
int find_shortest_path() {
    int distance[MAZE_HEIGHT][MAZE_WIDTH];
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            distance[i][j] = -1;
        }
    }

    distance[start_y][start_x] = 0;
    enqueue(start_x, start_y);

    while (dequeue(&start_x, &start_y)) {
        for (int i = 0; i < 4; i++) {
            int new_x = start_x + dx[i];
            int new_y = start_y + dy[i];

            if (is_valid(new_x, new_y)) {
                if (distance[new_y][new_x] == -1) {
                    distance[new_y][new_x] = distance[start_y][start_x] + 1;
                    enqueue(new_x, new_y);
                }
            }
        }
    }

    return distance[end_y][end_x];
}

// Print the maze
void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%d", maze[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Print the maze
    print_maze();

    // Find the shortest path from the starting point to the ending point
    int shortest_path = find_shortest_path();

    // Print the shortest path
    printf("The shortest path from the starting point to the ending point is %d.\n", shortest_path);

    return 0;
}