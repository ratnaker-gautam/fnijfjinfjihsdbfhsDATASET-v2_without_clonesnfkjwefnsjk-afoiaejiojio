//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <pthread.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int count;
} NodeList;

typedef struct {
    Node start;
    Node goal;
    NodeList path;
} AStarArgs;

int grid[WIDTH][HEIGHT] = {
    {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {0, 1, 1, 0, 1, 0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 1, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 0, 1, 1, 1, 0}
};

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool is_valid(Node node) {
    return node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT && grid[node.x][node.y] == 0;
}

void add_node(NodeList *list, Node node) {
    if (list->count < MAX_NODES) {
        list->nodes[list->count++] = node;
    }
}

void *a_star_pathfinding(void *args) {
    AStarArgs *astarArgs = (AStarArgs *)args;
    Node start = astarArgs->start;
    Node goal = astarArgs->goal;

    NodeList open_set = {.count = 0};
    NodeList closed_set = {.count = 0};

    add_node(&open_set, start);

    while (open_set.count > 0) {
        Node current = open_set.nodes[0];
        int lowest_f = heuristic(current, goal);

        for (int i = 1; i < open_set.count; i++) {
            int f_score = heuristic(open_set.nodes[i], goal);
            if (f_score < lowest_f) {
                current = open_set.nodes[i];
                lowest_f = f_score;
            }
        }

        for (int i = 0; i < open_set.count; i++) {
            if (open_set.nodes[i].x == current.x && open_set.nodes[i].y == current.y) {
                for (int j = i; j < open_set.count - 1; j++) {
                    open_set.nodes[j] = open_set.nodes[j + 1];
                }
                open_set.count--;
                break;
            }
        }

        add_node(&closed_set, current);

        if (current.x == goal.x && current.y == goal.y) {
            astarArgs->path = closed_set;
            return NULL;
        }

        Node neighbors[4] = {
            {current.x + 1, current.y},
            {current.x - 1, current.y},
            {current.x, current.y + 1},
            {current.x, current.y - 1}
        };

        for (int i = 0; i < 4; i++) {
            Node neighbor = neighbors[i];
            if (is_valid(neighbor)) {
                bool in_closed_set = false;
                for (int j = 0; j < closed_set.count; j++) {
                    if (closed_set.nodes[j].x == neighbor.x && closed_set.nodes[j].y == neighbor.y) {
                        in_closed_set = true;
                        break;
                    }
                }
                if (!in_closed_set) {
                    add_node(&open_set, neighbor);
                }
            }
        }
    }

    return NULL;
}

int main() {
    Node start = {0, 0};
    Node goal = {9, 9};
    AStarArgs args = {start, goal};
    pthread_t thread;

    clock_t start_time = clock();
    pthread_create(&thread, NULL, a_star_pathfinding, &args);
    pthread_join(thread, NULL);
    clock_t end_time = clock();

    printf("Path from (%d, %d) to (%d, %d):\n", start.x, start.y, goal.x, goal.y);
    for (int i = 0; i < args.path.count; i++) {
        printf("(%d, %d) ", args.path.nodes[i].x, args.path.nodes[i].y);
    }
    printf("\nExecution Time: %lf seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}