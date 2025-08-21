//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_PATHS 1000

typedef struct {
    int x;
    int y;
} Node;

Node nodes[MAX_NODES];
int num_nodes;

void generate_nodes() {
    srand(time(NULL));
    num_nodes = rand() % MAX_NODES + 2;

    for (int i = 0; i < num_nodes; i++) {
        nodes[i].x = rand() % 100;
        nodes[i].y = rand() % 100;
    }
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("(%d, %d)\n", nodes[i].x, nodes[i].y);
    }
}

void generate_paths() {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = i + 1; j < num_nodes; j++) {
            int path_length = rand() % MAX_PATHS + 1;
            int path[path_length];

            path[0] = i;
            for (int k = 1; k < path_length; k++) {
                int next_node = rand() % num_nodes;

                while (next_node == i || next_node == j) {
                    next_node = rand() % num_nodes;
                }

                path[k] = next_node;
            }

            printf("Path from (%d, %d) to (%d, %d): ", nodes[i].x, nodes[i].y, nodes[j].x, nodes[j].y);
            for (int k = 0; k < path_length; k++) {
                printf("%d ", path[k]);
            }
            printf("\n");
        }
    }
}

int main() {
    generate_nodes();
    print_nodes();
    generate_paths();

    return 0;
}