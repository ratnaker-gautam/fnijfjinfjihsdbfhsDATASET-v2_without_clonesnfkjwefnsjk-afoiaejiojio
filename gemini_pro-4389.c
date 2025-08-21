//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the grid size
#define GRID_SIZE 10

// Define the start and goal positions
#define START_X 0
#define START_Y 0
#define GOAL_X 9
#define GOAL_Y 9

// Define the obstacle positions
#define OBSTACLE_1_X 2
#define OBSTACLE_1_Y 2
#define OBSTACLE_2_X 5
#define OBSTACLE_2_Y 5

// Define the movement directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the visited array
int visited[GRID_SIZE][GRID_SIZE];

// Define the queue
struct queue_node {
    int x;
    int y;
    int direction;
    struct queue_node *next;
};

struct queue_node *queue_head = NULL;
struct queue_node *queue_tail = NULL;

// Define the mutex
pthread_mutex_t mutex;

// Define the condition variable
pthread_cond_t condition_variable;

// Define the thread function
void *thread_function(void *args) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the condition variable to be signaled
        pthread_cond_wait(&condition_variable, &mutex);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Check if the queue is empty
        if (queue_head == NULL) {
            continue;
        }

        // Get the next node from the queue
        struct queue_node *node = queue_head;
        queue_head = node->next;
        if (queue_head == NULL) {
            queue_tail = NULL;
        }

        // Check if the node is the goal
        if (node->x == GOAL_X && node->y == GOAL_Y) {
            // Found the goal!
            printf("Found the goal at (%d, %d)\n", node->x, node->y);
            exit(0);
        }

        // Check if the node has been visited
        if (visited[node->x][node->y] == 1) {
            // Already visited this node
            free(node);
            continue;
        }

        // Mark the node as visited
        visited[node->x][node->y] = 1;

        // Check if the node is an obstacle
        if (grid[node->x][node->y] == 1) {
            // This is an obstacle
            free(node);
            continue;
        }

        // Add the node's neighbors to the queue
        if (node->direction != UP) {
            struct queue_node *new_node = malloc(sizeof(struct queue_node));
            new_node->x = node->x - 1;
            new_node->y = node->y;
            new_node->direction = UP;
            new_node->next = NULL;
            if (queue_tail == NULL) {
                queue_head = new_node;
                queue_tail = new_node;
            } else {
                queue_tail->next = new_node;
                queue_tail = new_node;
            }
        }
        if (node->direction != RIGHT) {
            struct queue_node *new_node = malloc(sizeof(struct queue_node));
            new_node->x = node->x;
            new_node->y = node->y + 1;
            new_node->direction = RIGHT;
            new_node->next = NULL;
            if (queue_tail == NULL) {
                queue_head = new_node;
                queue_tail = new_node;
            } else {
                queue_tail->next = new_node;
                queue_tail = new_node;
            }
        }
        if (node->direction != DOWN) {
            struct queue_node *new_node = malloc(sizeof(struct queue_node));
            new_node->x = node->x + 1;
            new_node->y = node->y;
            new_node->direction = DOWN;
            new_node->next = NULL;
            if (queue_tail == NULL) {
                queue_head = new_node;
                queue_tail = new_node;
            } else {
                queue_tail->next = new_node;
                queue_tail = new_node;
            }
        }
        if (node->direction != LEFT) {
            struct queue_node *new_node = malloc(sizeof(struct queue_node));
            new_node->x = node->x;
            new_node->y = node->y - 1;
            new_node->direction = LEFT;
            new_node->next = NULL;
            if (queue_tail == NULL) {
                queue_head = new_node;
                queue_tail = new_node;
            } else {
                queue_tail->next = new_node;
                queue_tail = new_node;
            }
        }

        // Free the node
        free(node);
    }

    return NULL;
}

int main() {
    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Set the obstacles
    grid[OBSTACLE_1_X][OBSTACLE_1_Y] = 1;
    grid[OBSTACLE_2_X][OBSTACLE_2_Y] = 1;

    // Initialize the visited array
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            visited[i][j] = 0;
        }
    }

    // Initialize the queue
    struct queue_node *node = malloc(sizeof(struct queue_node));
    node->x = START_X;
    node->y = START_Y;
    node->direction = UP;
    node->next = NULL;
    queue_head = node;
    queue_tail = node;

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize the condition variable
    pthread_cond_init(&condition_variable, NULL);

    // Create the thread
    pthread_t thread;
    pthread_create(&thread, NULL, thread_function, NULL);

    // Signal the condition variable
    pthread_cond_signal(&condition_variable);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Destroy the condition variable
    pthread_cond_destroy(&condition_variable);

    return 0;
}