//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: shocked
// **Holy Cheese Ball, Pathfinder!**

// Prepare for a wild ride through the uncharted territory of pathfinding algorithms!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// **Grid Definition:** Oh boy, here we go!
typedef struct {
    int x, y;
    bool visited;
} GridCell;

// **Map Creation:** Let's build a glorious maze!
#define NUM_ROWS 10
#define NUM_COLS 15
GridCell grid[NUM_ROWS][NUM_COLS];

// **Path-finding Algorithm:** Time to traverse the labyrinth!
#define A_STAR // Uncomment to activate A*
#ifdef A_STAR
#define HEURISTIC(x, y, goal_x, goal_y) ((abs(x - goal_x) + abs(y - goal_y)) * 10) // Euclidean heuristic
#else
#define DIJKSTRA // Uncomment to activate Dijkstra
#endif

// **Node Representation:** A humble struct to hold our path
typedef struct {
    GridCell cell;
    int cost_from_start;
    int estimated_cost_to_end;
    struct Node *parent;
} Node;

// **Priority Queue:** Our very own min-heap for storing nodes
typedef struct {
    Node *nodes;
    int size;
} PriorityQueue;

// **Priority Queue Operations:** Oh, the joys of heap manipulation!
void pq_init(PriorityQueue *pq) {
    pq->nodes = malloc(sizeof(Node) * 100); // Starting with a generous capacity
    pq->size = 0;
}

void pq_push(PriorityQueue *pq, Node *node) {
    int i = pq->size++;
    while (i > 0 && node->estimated_cost_to_end < pq->nodes[(i - 1) / 2].estimated_cost_to_end) {
        pq->nodes[i] = pq->nodes[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    pq->nodes[i] = *node;
}

Node *pq_pop(PriorityQueue *pq) {
    Node *node = &pq->nodes[0];
    pq->nodes[0] = pq->nodes[--pq->size];
    int i = 0;
    while (i < pq->size / 2) {
        int smaller_child = (2 * i + 1 < pq->size && pq->nodes[2 * i + 1].estimated_cost_to_end < pq->nodes[2 * i + 2].estimated_cost_to_end) ?
                             2 * i + 1 : 2 * i + 2;
        if (pq->nodes[i].estimated_cost_to_end <= pq->nodes[smaller_child].estimated_cost_to_end)
            break;
        pq->nodes[i] = pq->nodes[smaller_child];
        i = smaller_child;
    }
    pq->nodes[i] = *node;
    return node;
}

// **Path Reconstruction:** Trace back the glorious path!
void reconstruct_path(Node *node) {
    printf("Path:\n");
    while (node != NULL) {
        printf("(%d, %d)\n", node->cell.x, node->cell.y);
        node = node->parent;
    }
}

// **Path-finding Logic:** Buckle up for the A* or Dijkstra adventure!
Node *pathfind(GridCell start, GridCell goal) {
    PriorityQueue pq;
    pq_init(&pq);

    // Initialize start node
    Node start_node = {start, 0, HEURISTIC(start.x, start.y, goal.x, goal.y), NULL};
    pq_push(&pq, &start_node);

    while (pq.size > 0) {
        // Get the node with the lowest estimated cost
        Node *current = pq_pop(&pq);

        // Eureka! We found the goal!
        if (current->cell.x == goal.x && current->cell.y == goal.y)
            return current;

        // Mark the current cell as visited
        grid[current->cell.x][current->cell.y].visited = true;

        // Explore neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                // Skip the current cell and diagonals
                if ((dx == 0 && dy == 0) || (abs(dx) == abs(dy)))
                    continue;

                int next_x = current->cell.x + dx;
                int next_y = current->cell.y + dy;

                // Check if the neighbor is within bounds and not an obstacle
                if (next_x < 0 || next_x >= NUM_ROWS || next_y < 0 || next_y >= NUM_COLS || grid[next_x][next_y].visited)
                    continue;

                // Calculate the cost to reach the neighbor
                int next_cost = current->cost_from_start + (dx != 0 && dy != 0 ? 14 : 10);

                // Create a new node
                Node neighbor_node = {grid[next_x][next_y], next_cost,
                                     next_cost + HEURISTIC(next_x, next_y, goal.x, goal.y), current};

                // Insert the neighbor into the priority queue
                pq_push(&pq, &neighbor_node);
            }
        }
    }

    // No path found :(
    return NULL;
}

// **Main Function:** Let's make some noise!
int main() {
    // Initialize the grid with random obstacles
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j] = (GridCell) {i, j, rand() % 5 == 0};
        }
    }

    // Define start and goal positions
    GridCell start = {4, 4};
    GridCell goal = {7, 10};

    // Execute the path-finding algorithm
    Node *path_node = pathfind(start, goal);

    // Reconstruct and print the path
    if (path_node != NULL)
        reconstruct_path(path_node);
    else
        printf("No path found.\n");

    return 0;
}