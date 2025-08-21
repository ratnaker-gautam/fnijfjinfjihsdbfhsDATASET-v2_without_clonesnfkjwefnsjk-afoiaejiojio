//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Alan Turing
#include <stdlib.h>
#include <stdio.h>

#define MAP_WIDTH  10
#define MAP_HEIGHT 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int distance;
} Node;

typedef struct {
    Node *nodes;
    int size;
} PriorityQueue;

PriorityQueue *create_priority_queue(int size) {
    PriorityQueue *queue = malloc(sizeof(PriorityQueue));
    queue->nodes = malloc(sizeof(Node) * size);
    queue->size = 0;
    return queue;
}

void enqueue(PriorityQueue *queue, Node node) {
    int i = queue->size;
    while (i > 0 && queue->nodes[i - 1].distance > node.distance) {
        queue->nodes[i] = queue->nodes[i - 1];
        i--;
    }
    queue->nodes[i] = node;
    queue->size++;
}

Node dequeue(PriorityQueue *queue) {
    queue->size--;
    return queue->nodes[queue->size];
}

Node make_node(Point position, int distance) {
    Node node = { position, distance };
    return node;
}

Point make_point(int x, int y) {
    Point point = { x, y };
    return point;
}

int is_valid_position(Point position) {
    return position.x >= 0 && position.x < MAP_WIDTH &&
           position.y >= 0 && position.y < MAP_HEIGHT;
}

int is_obstacle(Point position) {
    // Obstacles are placed in the corners of the map.
    return (position.x == 0 && position.y == 0) ||
           (position.x == 0 && position.y == MAP_HEIGHT - 1) ||
           (position.x == MAP_WIDTH - 1 && position.y == 0) ||
           (position.x == MAP_WIDTH - 1 && position.y == MAP_HEIGHT - 1);
}

int manhattan_distance(Point start, Point end) {
    return abs(start.x - end.x) + abs(start.y - end.y);
}

int main() {
    // Create a map of the world.
    int map[MAP_WIDTH][MAP_HEIGHT];
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = is_obstacle(make_point(i, j));
        }
    }

    // Set the start and end points.
    Point start = make_point(0, 0);
    Point end = make_point(MAP_WIDTH - 1, MAP_HEIGHT - 1);

    // Create a priority queue to store the nodes to be visited.
    PriorityQueue *queue = create_priority_queue(MAP_WIDTH * MAP_HEIGHT);

    // Add the start node to the queue.
    enqueue(queue, make_node(start, 0));

    // While the queue is not empty, continue searching.
    while (queue->size > 0) {
        // Get the node with the smallest distance from the start node.
        Node current_node = dequeue(queue);

        // If the current node is the end node, then we have found the path.
        if (current_node.position.x == end.x && current_node.position.y == end.y) {
            break;
        }

        // For each of the current node's neighbors, add it to the queue if it is a valid position and not an obstacle.
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                Point neighbor_position = make_point(current_node.position.x + i, current_node.position.y + j);
                if (is_valid_position(neighbor_position) && !is_obstacle(neighbor_position)) {
                    int distance = current_node.distance + 1;
                    enqueue(queue, make_node(neighbor_position, distance));
                }
            }
        }
    }

    // Print the path from the start node to the end node.
    Point current_position = end;
    while (current_position.x != start.x || current_position.y != start.y) {
        printf("(%d, %d) -> ", current_position.x, current_position.y);
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                Point neighbor_position = make_point(current_position.x + i, current_position.y + j);
                if (is_valid_position(neighbor_position) && !is_obstacle(neighbor_position) &&
                    map[neighbor_position.x][neighbor_position.y] == map[current_position.x][current_position.y] - 1) {
                    current_position = neighbor_position;
                }
            }
        }
    }
    printf("(%d, %d)\n", current_position.x, current_position.y);

    return 0;
}