//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAP_SIZE_X 10
#define MAP_SIZE_Y 10
#define MAX_RESULT_STEPS 100

// Sherlock's map
char map[MAP_SIZE_X][MAP_SIZE_Y];

// Sherlock's current position
int sherlock_x, sherlock_y;

// Moriarty's target position
int moriarty_x, moriarty_y;

// Queue for pathfinding
typedef struct node {
    int x, y;
    int steps;
    struct node * next;
} node;

node * head = NULL;
node * tail = NULL;

// Push a node to the queue
void push_queue(int x, int y, int steps) {
    node * new_node = (node *)malloc(sizeof(node));
    new_node->x = x;
    new_node->y = y;
    new_node->steps = steps;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
}

// Pop a node from the queue
node * pop_queue() {
    if (head == NULL) {
        return NULL;
    }

    node * temp = head;
    head = head->next;
    free(temp);

    return temp;
}

// Is the given position valid?
int is_valid(int x, int y) {
    return (x >= 0 && x < MAP_SIZE_X && y >= 0 && y < MAP_SIZE_Y && map[x][y] != '#');
}

// Find the shortest path from Sherlock to Moriarty
int find_shortest_path() {
    push_queue(sherlock_x, sherlock_y, 0);

    while (head != NULL) {
        node * current = pop_queue();

        // Check if we have reached Moriarty
        if (current->x == moriarty_x && current->y == moriarty_y) {
            return current->steps;
        }

        // Check the four adjacent positions
        if (is_valid(current->x + 1, current->y)) {
            push_queue(current->x + 1, current->y, current->steps + 1);
        }
        if (is_valid(current->x - 1, current->y)) {
            push_queue(current->x - 1, current->y, current->steps + 1);
        }
        if (is_valid(current->x, current->y + 1)) {
            push_queue(current->x, current->y + 1, current->steps + 1);
        }
        if (is_valid(current->x, current->y - 1)) {
            push_queue(current->x, current->y - 1, current->steps + 1);
        }
    }

    return -1;
}

// Print the result
void print_result(int steps) {
    if (steps == -1) {
        printf("Elementary, my dear Watson!\nMoriarty has escaped.");
    } else {
        printf("It's elementary, my dear Watson!\nSherlock can catch Moriarty in %d steps.", steps);
    }
}

// Main function
int main() {
    // Initialize the map
    for (int i = 0; i < MAP_SIZE_X; i++) {
        for (int j = 0; j < MAP_SIZE_Y; j++) {
            map[i][j] = '.';
        }
    }

    // Read the map
    int num_obstacles;
    scanf("%d", &num_obstacles);
    for (int i = 0; i < num_obstacles; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        map[x][y] = '#';
    }

    // Read Sherlock's position
    scanf("%d %d", &sherlock_x, &sherlock_y);

    // Read Moriarty's target position
    scanf("%d %d", &moriarty_x, &moriarty_y);

    // Find the shortest path
    int steps = find_shortest_path();

    // Print the result
    print_result(steps);

    return 0;
}