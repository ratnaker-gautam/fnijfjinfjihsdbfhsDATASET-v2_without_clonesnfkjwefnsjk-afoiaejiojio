//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 100

// The map is a 2D array of characters, where each character represents a different type of terrain.
// The possible terrain types are:
//   '.' - open space
//   '#' - wall
//   'S' - start position
//   'E' - end position
char map[MAP_WIDTH][MAP_HEIGHT];

// The path is a linked list of positions.
struct path_node {
    int x;
    int y;
    struct path_node *next;
};

// The queue is a linked list of paths.
struct queue_node {
    struct path_node *path;
    struct queue_node *next;
};

// The following functions are used to create and manipulate the map.

// Initialize the map to be empty.
void init_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = '.';
        }
    }
}

// Print the map to the console.
void print_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// The following functions are used to create and manipulate the path.

// Create a new path node.
struct path_node *create_path_node(int x, int y) {
    struct path_node *node = malloc(sizeof(struct path_node));
    node->x = x;
    node->y = y;
    node->next = NULL;
    return node;
}

// Add a new node to the end of the path.
void add_path_node(struct path_node **path, int x, int y) {
    struct path_node *node = create_path_node(x, y);
    if (*path == NULL) {
        *path = node;
    } else {
        struct path_node *curr = *path;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = node;
    }
}

// Free the memory allocated for the path.
void free_path(struct path_node *path) {
    while (path != NULL) {
        struct path_node *next = path->next;
        free(path);
        path = next;
    }
}

// The following functions are used to create and manipulate the queue.

// Create a new queue node.
struct queue_node *create_queue_node(struct path_node *path) {
    struct queue_node *node = malloc(sizeof(struct queue_node));
    node->path = path;
    node->next = NULL;
    return node;
}

// Add a new node to the end of the queue.
void add_queue_node(struct queue_node **queue, struct path_node *path) {
    struct queue_node *node = create_queue_node(path);
    if (*queue == NULL) {
        *queue = node;
    } else {
        struct queue_node *curr = *queue;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = node;
    }
}

// Remove the first node from the queue.
struct path_node *remove_queue_node(struct queue_node **queue) {
    if (*queue == NULL) {
        return NULL;
    } else {
        struct path_node *path = (*queue)->path;
        struct queue_node *next = (*queue)->next;
        free(*queue);
        *queue = next;
        return path;
    }
}

// Free the memory allocated for the queue.
void free_queue(struct queue_node *queue) {
    while (queue != NULL) {
        struct queue_node *next = queue->next;
        free_path(queue->path);
        free(queue);
        queue = next;
    }
}

// The following function is used to find the shortest path from the start position to the end position.

// Find the shortest path from the start position to the end position using the A* algorithm.
struct path_node *a_star(int start_x, int start_y, int end_x, int end_y) {
    // Create the start node.
    struct path_node *start_node = create_path_node(start_x, start_y);

    // Create the queue.
    struct queue_node *queue = NULL;

    // Add the start node to the queue.
    add_queue_node(&queue, start_node);

    // While the queue is not empty, do the following:
    while (queue != NULL) {
        // Remove the first node from the queue.
        struct path_node *curr_node = remove_queue_node(&queue);

        // If the current node is the end position, then return the path.
        if (curr_node->x == end_x && curr_node->y == end_y) {
            return curr_node;
        }

        // For each of the four adjacent nodes, do the following:
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // If the adjacent node is not a wall, then do the following:
                if (map[curr_node->x + i][curr_node->y + j] != '#') {
                    // Create a new node for the adjacent node.
                    struct path_node *new_node = create_path_node(curr_node->x + i, curr_node->y + j);

                    // Calculate the cost of the new node.
                    int cost = curr_node->x - start_x + curr_node->y - start_y + 1;

                    // Add the new node to the queue.
                    add_queue_node(&queue, new_node);
                }
            }
        }
    }

    // If the queue is empty, then there is no path from the start position to the end position.
    return NULL;
}

// The following function is used to test the pathfinding algorithm.

// Test the pathfinding algorithm by generating a random map and finding the shortest path from the start position to the end position.
void test_pathfinding() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Generate a random map.
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            if (rand() % 10 == 0) {
                map[i][j] = '#';
            }
        }
    }

    // Set the start position and the end position.
    int start_x = rand() % MAP_WIDTH;
    int start_y = rand() % MAP_HEIGHT;
    int end_x = rand() % MAP_WIDTH;
    int end_y = rand() % MAP_HEIGHT;

    // Find the shortest path from the start position to the end position.
    struct path_node *path = a_star(start_x, start_y, end_x, end_y);

    // If a path was found, then print the path to the console.
    if (path != NULL) {
        printf("The shortest path from (%d, %d) to (%d, %d) is:\n", start_x, start_y, end_x, end_y);
        while (path != NULL) {
            printf("(%d, %d)\n", path->x, path->y);
            path = path->next;
        }
    } else {
        printf("No path found from (%d, %d) to (%d, %d).\n", start_x, start_y, end_x, end_y);
    }

    // Free the memory allocated for the path.
    free_path(path);
}

// The main function.

int main() {
    // Test the pathfinding algorithm.
    test_pathfinding();

    return 0;
}